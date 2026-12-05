#ifndef VELA_STRING_INTERN_H
#define VELA_STRING_INTERN_H

#include <cstddef>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace vela::shared {
    struct InternedString {
        int id;

        // TODO: I really want to remove this size variable, since it is only used for setting the full width of the GreenToken.
        int size;

        auto operator<=>(const InternedString &a) const noexcept = default;
    };

    // This interner is extremely naive. Obviously, it can be completely optimized:
    //
    // 1. We know we are hashing strings, which are typically of short length (around 4-16 bytes), so we can
    //    optimize for this scenario. From Claude benchmarks, a custom RapidHash implementation was shown to
    //    perform 5x (2.52ns vs 11.32ns) better than std::hash<std::string_view> in raw hashing. In a usage
    //    scenario with a custom open addressing map, it was shown to always perform atleast 2x better.
    //
    // 2. std::unordered_map is not the most efficient map data structure. LLVM explictly advises against it
    //    in favor of their own, more performant implementation. See ref: https://maskray.me/blog/2026-06-07-recent-llvm-hash-table-improvements
    //    I would think a custom linear probing implementation would beat std::unordered_map. I think the Roslyn
    //    interner is a custom open addressing model too.
    //
    // 3. We could make use of a memory arena. But, this is question implementation dependant: it would be hard
    //    to remove elements from the arena in an LRU-like matter, for example. A generational removal model would
    //    be much easier pair with a memory arena.
    class StringInterner {
    public:
        InternedString intern(std::string_view str) {
            if (auto it = m_map.find(std::string(str)); it != m_map.end()) {
                return it->second;
            }

            InternedString id {
                .id = static_cast<int>(m_cache.size()),
                .size = static_cast<int>(str.size())
            };
            m_cache.emplace_back(str);
            m_map.emplace(m_cache.back(), id);

            return id;
        }

        std::string_view resolve(InternedString interned) const noexcept {
            return m_cache[static_cast<std::size_t>(interned.id)];
        }

    private:
        std::unordered_map<std::string, InternedString> m_map;
        std::vector<std::string> m_cache;
    };
} // namespace vela::shared

#endif //VELA_STRING_INTERN_H
