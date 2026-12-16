#ifndef VELA_GREEN_FACTORY_H
#define VELA_GREEN_FACTORY_H

#include <array>
#include <span>
#include <vector>

#include "green_node.h"
#include "shared/intrusive_ptr.h"

namespace vela::parse {
    class GreenNodeFactory {
    public:
        // We can avoid an unneeded std::vector allocation for spans of size 1 by just returning a
        // singular node instead of a list. From the callers perspective, this doesn't hinder us.
        GreenRef<const GreenNode> triviaListOrNode(std::span<GreenRef<const GreenTrivia>> items) {
            if (items.empty()) {
                return nullptr;
            }

            if (items.size() == 1) {
                return items.front();
            }

            const auto make = [&]() -> GreenRef<const GreenNode> {
                std::vector<GreenRef<const GreenNode>> trivias(items.begin(), items.end());
                return shared::make_intrusive<GreenTriviaList>(std::move(trivias));
            };

            if (items.size() > kMaxChildrenForCacheEligibility) {
                return make();
            }

        }

    private:
        static constexpr std::size_t kMaxChildrenForCacheEligibility = 3;
        static constexpr std::size_t kMaxCacheSize = 1 << 16;

        template <typename T, typename Eq, typename Make>
        static GreenRef<const T> lookup(const std::size_t hash, Eq &&eq, Make &&make) {

        }

        std::array<GreenRef<const GreenNode>, kMaxCacheSize> m_slots{};
    };
} // namespace vela::parse

#endif //VELA_GREEN_FACTORY_H
