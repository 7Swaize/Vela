#ifndef VELA_STRING_INTERN_H
#define VELA_STRING_INTERN_H

#include <cassert>
#include <cstddef>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace vela::shared {
    struct InternedString {
        // Id = 0 reserved for empty string.
        int id = 0;
        int size = 0;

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
        StringInterner() {
            auto [it, _] = m_map.emplace("", InternedString{});
            m_cache.push_back(it->first);
        }

        InternedString intern(std::string_view str) {
            if (str.empty()) {
                return InternedString{};
            }

            if (auto it = m_map.find(std::string(str)); it != m_map.end()) {
                return it->second;
            }

            InternedString interned {
                .id = static_cast<int>(m_cache.size()),
                .size = static_cast<int>(str.size())
            };

            auto [it, _] = m_map.emplace(std::string(str), interned);
            m_cache.push_back(it->first);

            return interned;
        }

        std::string_view resolve(InternedString interned) const noexcept {
            assert(static_cast<std::size_t>(interned.size) < m_cache.size());
            return m_cache[static_cast<std::size_t>(interned.id)];
        }

    private:
        std::unordered_map<std::string, InternedString> m_map;
        std::vector<std::string> m_cache;
    };
} // namespace vela::shared

#endif //VELA_STRING_INTERN_H
