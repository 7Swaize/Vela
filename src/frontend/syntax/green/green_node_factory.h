#ifndef VELA_GREEN_NODE_FACTORY_H
#define VELA_GREEN_NODE_FACTORY_H

#include <array>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <iterator>
#include <memory>
#include <span>
#include <type_traits>
#include <vector>

#include "green_node.h"

namespace vela::parse {
    // A lossy cache (i.e. no probing or other special collision-handling mechanisms). When we have a collision
    // on a slot, we just override with the newer value. This essentially follows the same methodology that roslyn uses.
    // See ref: https://github.com/dotnet/roslyn/blob/main/src/Compilers/Core/Portable/Syntax/InternalSyntax/SyntaxNodeCache.cs
    //
    // TODO: At some point I want to see the cache-hit rate.
    class GreenNodeFactory {
    public:
        GreenNodeFactory() = default;

        GreenNodeFactory(const GreenNodeFactory &) = delete;
        GreenNodeFactory &operator=(const GreenNodeFactory &) = delete;
        GreenNodeFactory(GreenNodeFactory &&) = default;
        GreenNodeFactory &operator=(GreenNodeFactory &&) = default;

        template <typename T, typename... Children>
            requires (std::convertible_to<Children, GreenRef<const GreenNode>> && ...) &&
                std::is_base_of_v<GreenNodeN<T, sizeof...(Children)>, T> &&
                GreenNodeSupportsFactory<T, std::array<GreenRef<const GreenNode>, sizeof...(Children)>>
        GreenRef<const T> make(Children &&...children) const {
            constexpr NodeKind kind = GreenKindOf<T>::value;
            const auto build = [&] -> GreenRef<const T> {
                return T::make(std::forward<Children>(children)...);
            };

            if constexpr (sizeof...(Children) > kMaxChildrenForCacheEligibility) {
                return build();
            } else {
                std::array<const GreenNode *, sizeof...(Children)> kids = { children.get()... };

                return getOrCreate<T>(kind, build, kids);
            }
        }

        GreenRef<const GreenNodeList> makeList(NodeKind kind, std::span<GreenRef<const GreenNode>> children) const {
            assert((kind == NodeKind::ListSyntax || kind == NodeKind::SeparatedListSyntax)
                && "target kind must be of variable-length list");

            if (children.empty()) {
                return nullptr;
            }

            const auto build = [&] -> GreenRef<const GreenNodeList> {
                std::vector buffer(std::make_move_iterator(children.begin()), std::make_move_iterator(children.end()));
                return GreenNodeList::create(kind, std::move(buffer));
            };

            if (children.size() > kMaxChildrenForCacheEligibility) {
                return build();
            }

            // Stack alloc of max 3 pointers should be negligible.
            std::array<const GreenNode *, kMaxChildrenForCacheEligibility> buffer{};
            for (std::size_t i = 0; i < children.size(); ++i) {
                buffer[i] = children[i].get();
            }

            return getOrCreate<GreenNodeList>(kind, build, std::span(buffer.data(), children.size()));
        }

    private:
        static constexpr std::size_t kMaxChildrenForCacheEligibility = 3;
        static constexpr std::size_t kMaxCacheSize = 1 << 16;

        static bool isCacheable(const GreenNode *node);
        static bool allCacheable(std::span<const GreenNode *> nodes);

        static std::size_t hashOf(NodeKind kind, std::span<const GreenNode *const> kids);

        static bool matches(const GreenNode *node, NodeKind kind, std::span<const GreenNode *> kids);

        template <typename T, typename F>
            requires std::is_base_of_v<GreenNode, T> &&
                std::is_invocable_r_v<GreenRef<const T>, F>
        GreenRef<const T> getOrCreate(NodeKind kind, F &&factory, std::span<const GreenNode *> children) const {
            if (!allCacheable(children)) {
                return std::forward<F>(factory)();
            }

            GreenRef<const GreenNode> &slot = m_slots.get()->operator[](hashOf(kind, children) % kMaxCacheSize);

            if (matches(slot.get(), kind, children)) {
                return GreenRef<const T>(static_cast<const T *>(slot.get()));
            }

            GreenRef<const T> ref = std::forward<F>(factory)();
            if (isCacheable(ref.get())) {
                slot = ref;
            }

            return ref;
        }

        // 65,536 slots at 8 bytes each. No need to store it inline on stack; we move it to the heap.
        std::unique_ptr<std::array<GreenRef<const GreenNode>, kMaxCacheSize>> m_slots =
            std::make_unique<std::array<GreenRef<const GreenNode>, kMaxCacheSize>>();
    };
} // namespace vela::parse

#endif //VELA_GREEN_NODE_FACTORY_H
