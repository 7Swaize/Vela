#include <algorithm>
#include <cstdint>

#include "green_node_factory.h"

namespace vela::parse {
    bool GreenNodeFactory::isCacheable(const GreenNode *node) {
        return node == nullptr || (static_cast<std::size_t>(node->slotCount()) <= kMaxChildrenForCacheEligibility
                && (node->flags() & NodeFlags::InheritMask) == NodeFlags::IsNotMissing);
    }

    bool GreenNodeFactory::allCacheable(std::span<const GreenNode *> nodes) {
        return std::ranges::all_of(nodes, isCacheable);
    }

    // I trust Claude that this is correct.
    std::size_t GreenNodeFactory::hashOf(NodeKind kind, std::span<const GreenNode *const> kids) {
        const auto mix = [](std::uint64_t h, std::uint64_t v) {
            return h ^ (v + 0x9E3779B97F4A7C15ull + (h << 6) + (h >> 2));
        };

        std::uint64_t h = static_cast<std::uint64_t>(kind);
        for (const GreenNode *kid : kids) {
            h = mix(h, reinterpret_cast<std::uintptr_t>(kid));
        }

        h ^= h >> 33;
        h *= 0xFF51AFD7ED558CCDull;
        h ^= h >> 33;
        h *= 0xC4CEB9FE1A85EC53ull;
        h ^= h >> 33;
        return h;
    }

    bool GreenNodeFactory::matches(const GreenNode *node, NodeKind kind, std::span<const GreenNode *> kids) {
        if (node == nullptr || node->kind() != kind || static_cast<std::size_t>(node->slotCount()) != kids.size()) {
            return false;
        }

        for (std::size_t i = 0; i < kids.size(); ++i) {
            if (node->slot(static_cast<int>(i)) != kids[i]) {
                return false;
            }
        }

        return true;
    }
} // namespace vela::parse