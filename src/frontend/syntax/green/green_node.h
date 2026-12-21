#ifndef VELA_GREEN_NODE_H
#define VELA_GREEN_NODE_H

#include <algorithm>
#include <array>
#include <cassert>
#include <concepts>
#include <span>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <vector>

#include "green_node_fwds.h"
#include "frontend/diagnostic.h"
#include "shared/preprocessor.h"
#include "shared/string_intern.h"
#include "shared/typing.h"

namespace vela::parse {
    enum class NodeKind : uint16_t {
#define X(Kind) Kind,
        VELA_NODE_KINDS(X)
#undef X
    };

    // This just allows us to avoid having to put a static constexpr 'kKind' member on each concrete instance.
    template <typename T> struct GreenKindOf;
#define X(Kind) template <> struct GreenKindOf<Green##Kind> { static constexpr NodeKind value = NodeKind::Kind; };
    VELA_NONTERMINAL_SYNTAX_NODE_KINDS(X)
#undef X

    enum class NodeFlags : uint16_t {
        None = 0,
        IsNotMissing = 1 << 0,

        // This node contains the diagnostics directly (i.e. not inherited).
        HasDiagnosticsDirectly = 1 << 1,

        // Inherited upwards
        ContainsDiagnostics = 1 << 2,
        ContainsSkippedText = 1 << 3,

        InheritMask = IsNotMissing | ContainsDiagnostics | ContainsSkippedText
    };

    constexpr NodeFlags operator&(NodeFlags lhs, NodeFlags rhs) {
        return static_cast<NodeFlags>(
            static_cast<std::underlying_type_t<NodeFlags>>(lhs) & static_cast<std::underlying_type_t<NodeFlags>>(rhs)
        );
    }

    constexpr NodeFlags operator|(NodeFlags lhs, NodeFlags rhs) {
        return static_cast<NodeFlags>(
            static_cast<std::underlying_type_t<NodeFlags>>(lhs) | static_cast<std::underlying_type_t<NodeFlags>>(rhs)
        );
    }

    struct GreenCreationAccess {
        template <shared::ConcreteClass T, typename... Args> requires std::is_base_of_v<GreenNode, T>
        static GreenRef<const T> make(Args &&...args) {
            return GreenRef<const T>(new T(std::forward<Args>(args)...));
        }

        template <typename T, typename... Args>
        static constexpr bool can_make = requires(Args &&...args) {
            { T::make(std::forward<Args>(args)...) } -> std::same_as<GreenRef<const T>>;
        };
    };

    template <typename T, typename... Args>
    concept GreenRefMakeableWith = GreenCreationAccess::can_make<T, Args...>;

    class GreenNode {
    public:
        GreenNode(const GreenNode &) = delete;
        GreenNode& operator=(const GreenNode &) = delete;

        virtual ~GreenNode() {
            if (hasFlag(NodeFlags::HasDiagnosticsDirectly)) {
                m_diagnosticsTable.erase(this);
            }
        }

        // This method should really be the only thing interacting with raw GreenRef<T> instances.
        // It should be te gateway between GreenRef<T> and a 'T *'.
        //
        // Reasons:
        // 1. This simplifies the API. Removes unneeded ref-count increment and decrements, and it's just simpler to use.
        // 2. It simplifies the refactor.
        virtual const GreenNode *slot(int index) const = 0;

        virtual GreenRef<const GreenNode> withDiagnostics(std::vector<Diagnostic *> diagnostics) const = 0;

        int slotCount() const {
            // It is highly unlikely we have a node with more than 4096 slots.
            if (VELA_UNLIKELY(m_data.slotCount() == SlotCountOverflow)) {
                return slotCountSlow();
            }

            return m_data.slotCount();
        }

        NodeKind kind() const { return m_kind; }

        // This allows us to avoid the virtual call on this method.
        // However, this relies on the fact that every type of token is contained within the macro 'VELA_TERMINAL_SYNTAX_NODE_KINDS'.
        // If not, a singular check like this is not valid, and we would have to disjointly check the other range of tokens.
        bool isToken() const {
            return m_kind >= NodeKind::EofToken && m_kind <= NodeKind::ErrorToken;
        }
        bool isNode() const { return !isToken(); }

        // This allows us to avoid the virtual call on this method.
        // However, this relies on the fact that every type of trivia is contained within the macro 'VELA_TRIVIA_SYNTAX_NODE_KINDS'.
        // If not, a singular check like this is not valid, and we would have to disjointly check the other range of trivia.
        bool isTrivia() const {
            return m_kind >= NodeKind::NewlineTrivia && m_kind <= NodeKind::UnexpectedToken;
        }

        NodeFlags flags() const { return m_data.flags(); }
        bool hasFlag(NodeFlags flag) const { return static_cast<int>(m_data.flags() & flag); }

        bool containsDiagnostics() const { return hasFlag(NodeFlags::ContainsDiagnostics); }
        bool containsSkippedText() const { return hasFlag(NodeFlags::ContainsSkippedText); }
        bool isMissing() const { return !hasFlag(NodeFlags::IsNotMissing); }

        NodePos fullWidth() const { return m_fullWidth; }
        NodePos width() const { return m_fullWidth - leadingTriviaWidth() - trailingTriviaWidth(); }
        virtual NodePos leadingTriviaWidth() const {
            return m_fullWidth != 0 ? firstTerminal()->leadingTriviaWidth() : 0;
        }
        virtual NodePos trailingTriviaWidth() const {
            return m_fullWidth != 0 ? lastTerminal()->trailingTriviaWidth() : 0;
        }
        bool hasLeadingTrivia() const { return leadingTriviaWidth() > 0; }
        bool hasTrailingTrivia() const { return trailingTriviaWidth() > 0; }

        const GreenNode *firstTerminal() const {
            const GreenNode *node = this;

            do {
                const GreenNode *first = nullptr;
                for (int i = 0; i < node->slotCount(); ++i) {
                    first = node->slot(i);
                    if (first != nullptr) {
                        break;
                    }
                }
                node = first;
            } while (node && node->slotCount() > 0);

            return node;
        }

        const GreenNode *lastTerminal() const {
            const GreenNode *node = this;

            do {
                const GreenNode *first = nullptr;
                for (int i = node->slotCount() - 1; i >= 0; --i) {
                    first = node->slot(i);
                    if (first != nullptr) {
                        break;
                    }
                }
                node = first;
            } while (node && node->slotCount() > 0);

            return node;
        }

        virtual int getSlotOffset(int idx) const {
            int offset = 0;
            for (int i = 0; i < idx; ++i) {
                if (const GreenNode *child = slot(i); child != nullptr) {
                    offset += child->m_fullWidth;
                }
            }

            return offset;
        }

        std::span<Diagnostic *> diagnostics() const {
            if (hasFlag(NodeFlags::HasDiagnosticsDirectly)) {
                if (const auto it = m_diagnosticsTable.find(this); it != m_diagnosticsTable.end()) {
                    return it->second;
                }
            }

            return {};
        }

        virtual void unlinkChildrenForRefCountedCollection(std::vector<const GreenNode *> &worklist) {
            (void)worklist;
        }

    protected:
        explicit GreenNode(NodeKind kind) : m_kind(kind) { }

        GreenNode(NodeKind kind, std::vector<Diagnostic *> diagnostics) : m_kind(kind) {
            if (!diagnostics.empty()) {
                m_data.setFlags(NodeFlags::HasDiagnosticsDirectly | NodeFlags::ContainsDiagnostics);
                m_diagnosticsTable[this] = std::move(diagnostics);
            }
        }

        virtual int slotCountSlow() const {
            assert(false && "the implementation should override if this is called");
            return 0;
        }

        void setFlags(NodeFlags flags) { m_data.setFlags(flags); }
        void setSlotCount(int n) {
            m_data.setSlotCount(static_cast<uint16_t>(std::min<int>(n, SlotCountOverflow)));
        }
        void setFullWidth(NodePos width) { m_fullWidth = width; }

        void adjustFlagsAndWidth(const GreenNode *node) {
            m_data.setFlags(node->m_data.flags() & NodeFlags::InheritMask);
            m_fullWidth += node->m_fullWidth;
        }

        // This allows us to avoid creating a new node if there are actually no diagnostics to attach.
        bool canElideCreationWithDiagnosticsUnchanged(const std::vector<Diagnostic *> &diagnostics) const {
            return diagnostics.empty() && !hasFlag(NodeFlags::HasDiagnosticsDirectly);
        }

        static void childUnlinkHelperForRefCountedCollection(GreenRef<const GreenNode> &ref, std::vector<const GreenNode *> &worklist) {
            if (const GreenNode *ptr = ref.detach(); ptr != nullptr && --ptr->m_refCount == 0) {
                worklist.push_back(ptr);
            }
        }

        inline static std::unordered_map<const GreenNode *, std::vector<Diagnostic *>> m_diagnosticsTable;

        constexpr static uint16_t SlotCountOverflow = 0b0000111111111111;

    private:
        struct NodeDataPacked {
            uint16_t slotCount() const {
                return data & SlotCountMask;
            }

            NodeFlags flags() const {
                return static_cast<NodeFlags>((data & FlagsMask) >> ShiftCountForFlags);
            }

            void setFlags(NodeFlags flags) {
                data |= static_cast<uint16_t>(static_cast<uint16_t>(flags) << ShiftCountForFlags);
            }

            void setSlotCount(uint16_t slotCount) {
                data = (data & ~SlotCountMask) | (slotCount & SlotCountMask);
            }

            uint16_t data = 0;
        private:
            constexpr static uint16_t SlotCountMask = 0b0000111111111111;
            constexpr static uint16_t FlagsMask = 0b1111000000000000;
            constexpr static int ShiftCountForFlags = 12;
        };

        friend struct shared::intrusive_access;

        void intrusive_ptr_add_ref() const noexcept {
            ++m_refCount;
        }

        void intrusive_ptr_release_ref() const noexcept {
            if (--m_refCount == 0) {
                destroy(this);
            }
        }

        static void destroy(const GreenNode *root);

        NodeKind m_kind;
        NodeDataPacked m_data;
        NodePos m_fullWidth = 0;

        mutable uint32_t m_refCount = 0;

    private:
        // These exist for asserts related to ref counts in slots
        VELA_DEBUG_FRIEND(template <typename Derived, int N> friend class GreenNodeN)
        VELA_DEBUG_FRIEND(friend class GreenNodeList)
    };

    class GreenTrivia final : public GreenNode {
    public:
        static GreenRef<const GreenTrivia> create(NodeKind kind,
                                                  std::string_view text,
                                                  std::vector<Diagnostic *> diagnostics = {}) {
            return GreenCreationAccess::make<GreenTrivia>(kind, text, std::move(diagnostics));
        }

        GreenRef<const GreenNode> withDiagnostics(std::vector<Diagnostic *> diagnostics) const override {
            if (canElideCreationWithDiagnosticsUnchanged(diagnostics)) {
                return GreenRef<const GreenNode>(this);
            }

            return GreenCreationAccess::make<GreenTrivia>(kind(), m_text, std::move(diagnostics));
        }

        std::string_view text() const { return m_text; }

        const GreenNode *slot(int index) const override {
            assert(false && "trivia is nonternial; it cannot have children");
            (void)index;
            return nullptr;
        }

        NodePos leadingTriviaWidth() const override { return 0; }
        NodePos trailingTriviaWidth() const override { return 0; }

    private:
        friend struct GreenCreationAccess;

        GreenTrivia(NodeKind kind, std::string_view text, std::vector<Diagnostic *> diagnostics)
            : GreenNode(kind, std::move(diagnostics)), m_text(text)
        {
            setFlags(kind == NodeKind::UnexpectedToken
                ? NodeFlags::IsNotMissing | NodeFlags::ContainsSkippedText
                : NodeFlags::IsNotMissing
            );

            setFullWidth(static_cast<NodePos>(text.size()));
        }

        std::string_view m_text;
    };

    class GreenToken final : public GreenNode {
    public:
        static GreenRef<const GreenToken> create(NodeKind kind,
                                                 shared::InternedString text,
                                                 GreenRef<const GreenNode> leading = nullptr,
                                                 GreenRef<const GreenNode> trailing = nullptr,
                                                 std::vector<Diagnostic *> diagnostics = {}) {
            assert(kind != NodeKind::UnexpectedToken);
            return GreenCreationAccess::make<GreenToken>(
                kind, NodeFlags::IsNotMissing, text,
                std::move(leading), std::move(trailing),
                std::move(diagnostics)
            );
        }

        static GreenRef<const GreenToken> createMissing(NodeKind expectedKind) {
            return GreenCreationAccess::make<GreenToken>(
                expectedKind, NodeFlags::None, shared::InternedString{},
                nullptr, nullptr, std::vector<Diagnostic *>{}
            );
        }

        GreenRef<const GreenNode> withDiagnostics(std::vector<Diagnostic *> diagnostics) const override {
            if (canElideCreationWithDiagnosticsUnchanged(diagnostics)) {
                return GreenRef<const GreenNode>(this);
            }

            return GreenCreationAccess::make<GreenToken>(
                kind(),
                isMissing() ? NodeFlags::None : NodeFlags::IsNotMissing,
                m_internedText, m_leading, m_trailing,
                std::move(diagnostics)
            );
        }

        shared::InternedString internedText() const { return m_internedText; }
        const GreenNode *leading() const { return m_leading.get(); }
        const GreenNode *trailing() const { return m_trailing.get(); }

        const GreenNode *slot(int index) const override {
            assert(false && "tokens are nonterminal; it cannot have children");
            (void)index;
            return nullptr;
        }

        NodePos leadingTriviaWidth() const override {
            return m_leading != nullptr ? m_leading->fullWidth() : 0;
        }
        NodePos trailingTriviaWidth() const override {
            return m_trailing != nullptr ? m_trailing->fullWidth() : 0;
        }

        void unlinkChildrenForRefCountedCollection(std::vector<const GreenNode *> &worklist) override {
            childUnlinkHelperForRefCountedCollection(m_leading, worklist);
            childUnlinkHelperForRefCountedCollection(m_trailing, worklist);
        }

    private:
        friend struct GreenCreationAccess;

        GreenToken(NodeKind kind, NodeFlags flags, shared::InternedString internedText,
                   GreenRef<const GreenNode> leading, GreenRef<const GreenNode> trailing,
                   std::vector<Diagnostic *> diagnostics)
            : GreenNode(kind, std::move(diagnostics)), m_internedText(internedText),
              m_leading(std::move(leading)), m_trailing(std::move(trailing))
        {
            setFlags(flags);
            setFullWidth(static_cast<NodePos>(m_internedText.size));

            if (m_leading != nullptr) {
                adjustFlagsAndWidth(m_leading.get());
            }

            if (m_trailing != nullptr) {
                adjustFlagsAndWidth(m_trailing.get());
            }
        }

        shared::InternedString m_internedText;
        GreenRef<const GreenNode> m_leading;
        GreenRef<const GreenNode> m_trailing;
    };

    template <typename Derived, int N>
    class GreenNodeN : public GreenNode {
    public:
        GreenRef<const GreenNode> withDiagnostics(std::vector<Diagnostic *> diagnostics) const override {
            if (canElideCreationWithDiagnosticsUnchanged(diagnostics)) {
                return GreenRef<const GreenNode>(this);
            }

            return GreenCreationAccess::make<Derived>(std::array<GreenRef<const GreenNode>, N>(m_slots), std::move(diagnostics));
        }

        const GreenNode *slot(int index) const override {
            if (VELA_UNLIKELY(index < 0 || index >= N)) {
                return nullptr;
            }

            const GreenNode *ref = m_slots[static_cast<std::size_t>(index)].get();
            assert(ref == nullptr || ref->m_refCount > 0);

            return ref;
        }

        void unlinkChildrenForRefCountedCollection(std::vector<const GreenNode *> &worklist) override final {
            for (GreenRef<const GreenNode>& ref : m_slots) {
                childUnlinkHelperForRefCountedCollection(ref, worklist);
            }
        }

    protected:
        explicit GreenNodeN(std::array<GreenRef<const GreenNode>, N> &&slots, std::vector<Diagnostic *> diagnostics = {})
            : GreenNode(GreenKindOf<Derived>::value, std::move(diagnostics)), m_slots(std::move(slots))
        {
            static_assert(std::derived_from<Derived, GreenNodeN>, "CRTP-derived-type must be valid");

            setSlotCount(N);
            for (const GreenRef<const GreenNode>& ref : m_slots) {
                if (ref != nullptr) {
                    adjustFlagsAndWidth(ref.get());
                }
            }
        }

    private:
        friend struct GreenCreationAccess;

        std::array<GreenRef<const GreenNode>, N> m_slots;
    };

    class GreenNodeList : public GreenNode {
    public:
        static GreenRef<const GreenNodeList> create(NodeKind kind, std::vector<GreenRef<const GreenNode>> slots) {
            return GreenCreationAccess::make<GreenNodeList>(kind, std::move(slots));
        }

        GreenRef<const GreenNode> withDiagnostics(std::vector<Diagnostic *> diagnostics) const override {
            if (canElideCreationWithDiagnosticsUnchanged(diagnostics)) {
                return GreenRef<const GreenNode>(this);
            }

            return GreenCreationAccess::make<GreenNodeList>(kind(), m_slots, std::move(diagnostics));
        }

        const GreenNode *slot(int index) const override {
            if (VELA_UNLIKELY(index < 0 || index >= static_cast<int>(m_slots.size()))) {
                return nullptr;
            }

            const GreenNode *target = m_slots[static_cast<std::size_t>(index)].get();
            assert(target == nullptr || target->m_refCount > 0);

            return target;
        }

        void unlinkChildrenForRefCountedCollection(std::vector<const GreenNode *> &worklist) override final {
            for (GreenRef<const GreenNode>& ref : m_slots) {
                childUnlinkHelperForRefCountedCollection(ref, worklist);
            }
        }

    protected:
        int slotCountSlow() const override {
            return static_cast<int>(m_slots.size());
        }

    private:
        friend struct GreenCreationAccess;

        GreenNodeList(NodeKind kind, std::vector<GreenRef<const GreenNode>> slots, std::vector<Diagnostic *> diagnostics = {})
            : GreenNode(kind, std::move(diagnostics)), m_slots(std::move(slots))
        {
            setSlotCount(static_cast<int>(m_slots.size()));
            for (const GreenRef<const GreenNode> &ref : m_slots) {
                if (ref != nullptr) {
                    adjustFlagsAndWidth(ref.get());
                }
            }
        }

        std::vector<GreenRef<const GreenNode>> m_slots;
    };
} // namespace vela::parse

#endif //VELA_GREEN_NODE_H
