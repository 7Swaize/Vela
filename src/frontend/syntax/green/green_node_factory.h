#ifndef VELA_GREEN_FACTORY_H
#define VELA_GREEN_FACTORY_H

#include <array>
#include <concepts>
#include <cstddef>
#include <memory>
#include <span>
#include <type_traits>

#include "green_node.h"
#include "shared/intrusive_ptr.h"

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
                std::is_base_of_v<GreenNodeN<sizeof...(Children)>, T>
        GreenRef<const T> create(Children &&...children) const {
            constexpr NodeKind kind = GreenKindOf<T>::value;

            if constexpr (sizeof...(Children) > kMaxChildrenForCacheEligibility) {
                return shared::make_intrusive<T>(kind, std::forward<Children>(children)...);
            } else {
                std::array<const GreenNode *, sizeof...(Children)> kids = { children.get()... };

                if (!allCacheable(kids)) {
                    return shared::make_intrusive<T>(kind, std::forward<Children>(children)...);
                }

                GreenRef<const GreenNode> &slot = m_slots.get()->operator[](hashOf(kind, kids) % kMaxCacheSize);

                if (matches(slot.get(), kind, kids)) {
                    return GreenRef<const T>(static_cast<const T *>(slot.get()));
                }

                GreenRef<const T> ref = shared::make_intrusive<T>(kind, std::forward<Children>(children)...);
                if (isCacheable(ref.get())) {
                    slot = ref;
                }

                return ref;
            }
        }

        template <typename T, typename F>
            requires std::is_base_of_v<GreenNodeList, T> &&
                std::is_invocable_r_v<GreenRef<const T>, F, std::span<const GreenRef<const GreenNode>>>
        GreenRef<const T> create(F &&factory, std::span<const GreenRef<const GreenNode>> children) const {
            if (children.empty()) {
                return nullptr;
            }

            if (children.size() > kMaxChildrenForCacheEligibility) {
                return std::forward<F>(factory)(children);
            }

            std::array<const GreenNode *, kMaxChildrenForCacheEligibility> buffer{};
            for (std::size_t i = 0; i < children.size(); ++i) {
                buffer[i] = children[i].get();
            }
            const std::span kids(buffer.data(), children.size());

            if (!allCacheable(kids)) {
                return std::forward<F>(factory)(children);
            }

            constexpr NodeKind kind = GreenKindOf<T>::value;
            GreenRef<const GreenNode> &slot = m_slots.get()->operator[](hashOf(kind, kids) % kMaxCacheSize);

            if (matches(slot.get(), kind, kids)) {
                return GreenRef<const T>(static_cast<const T *>(slot.get()));
            }

            GreenRef<const T> ref = std::forward<F>(factory)(children);
            if (isCacheable(ref.get())) {
                slot = ref;
            }

            return ref;
        }


    private:
        static constexpr std::size_t kMaxChildrenForCacheEligibility = 3;
        static constexpr std::size_t kMaxCacheSize = 1 << 16;

        static bool isCacheable(const GreenNode *node);
        static bool allCacheable(std::span<const GreenNode *> nodes);

        static std::size_t hashOf(NodeKind kind, std::span<const GreenNode *const> kids);

        static bool matches(const GreenNode *node, NodeKind kind, std::span<const GreenNode *> kids);

        // 65,536 slots at 8 bytes each. No need to store it inline on stack; we move it to the heap.
        std::unique_ptr<std::array<GreenRef<const GreenNode>, kMaxCacheSize>> m_slots =
            std::make_unique<std::array<GreenRef<const GreenNode>, kMaxCacheSize>>();
    };
} // namespace vela::parse

#endif //VELA_GREEN_FACTORY_H
