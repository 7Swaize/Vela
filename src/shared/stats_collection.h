#ifndef VELA_STATS_COLLECTION_H
#define VELA_STATS_COLLECTION_H

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <vector>

#ifndef VELA_STATS
    #define VELA_STATS 0
#endif
#ifndef VELA_STATS_AREA_LEXER
    #define VELA_STATS_AREA_LEXER VELA_STATS
#endif
#ifndef VELA_STATS_AREA_PARSER
    #define VELA_STATS_AREA_PARSER VELA_STATS
#endif

namespace vela::shared {
    // See ref: https://llvm.org/doxygen/Statistic_8h_source.html
    template <bool Enabled>
    class Counter;

    template <>
    class Counter<false> {
    public:
        constexpr Counter(const char*, const char*) { }
        constexpr Counter &operator++() { return *this; }
        constexpr Counter &operator--() { return *this; }
        constexpr Counter &operator+=(std::uint64_t) { return *this; }
        constexpr Counter &operator-=(std::uint64_t) { return *this; }

        constexpr Counter &setIfGreaterThanCurrent(std::uint64_t) { return *this; }
    };

    template <>
    class Counter<true>;

    inline std::vector<const Counter<true> *> &get_counter_registry() {
        static std::vector<const Counter<true> *> counters{};
        return counters;
    }

    template <>
    class Counter<true> {
    public:
        Counter(const char *area, const char *name)
            : m_area(area), m_name(name)
        {
            get_counter_registry().push_back(this);
        }

        Counter &operator++() {
            m_v.fetch_add(1, std::memory_order_relaxed);
            return *this;
        }

        Counter &operator--() {
            m_v.fetch_sub(1, std::memory_order_relaxed);
            return *this;
        }

        Counter &operator+=(std::uint64_t v) {
            if (v == 0) {
                return *this;
            }

            m_v.fetch_add(v, std::memory_order_relaxed);
            return *this;
        }

        Counter &operator-=(std::uint64_t v) {
            if (v == 0) {
                return *this;
            }

            m_v.fetch_sub(v, std::memory_order_relaxed);
            return *this;
        }

        constexpr Counter &setIfGreaterThanCurrent(std::uint64_t v) {
            std::uint64_t current = m_v.load(std::memory_order_relaxed);
            while (v > current && !m_v.compare_exchange_weak(current, v, std::memory_order_relaxed)) { }
            return *this;
        }

        void print() const {
            std::printf("%-8s %-16s %10llu \n", m_area, m_name, m_v.load());
        }

    private:
        const char *m_area, *m_name;
        std::atomic<std::uint64_t> m_v{0};
    };

    inline void dump_all() {
        for (const Counter<true> *counter : get_counter_registry()) {
            counter->print();
        }
    }
} // namespace vela::shared


#define VELA_AREA_STATISTIC(area, name) \
    [[maybe_unused]] static ::vela::shared::Counter<(VELA_STATS_AREA_##area != 0)> name{#area, #name}

#define VELA_ALWAYS_ENABLED_STATISTIC(area, name) \
    [[maybe_unused]] static ::vela::shared::Counter<true> name{#area, #name}

#endif //VELA_STATS_COLLECTION_H
