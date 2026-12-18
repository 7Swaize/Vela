#ifndef VELA_TEXT_CHANGE_H
#define VELA_TEXT_CHANGE_H

#include <algorithm>
#include <concepts>
#include <cstdint>
#include <vector>

#include "shared/helpers.h"
#include "syntax/green/green_node_fwds.h"
#include "syntax/green/green_lex.h"

namespace vela::parse {
    class TextChangeRange {
    public:
        using Range = shared::Range<NodePos>;

        constexpr TextChangeRange() noexcept = default;
        constexpr TextChangeRange(Range range, NodePos newLength) noexcept
            : m_range(range), m_newLength(newLength) { }

        constexpr const Range& range() const noexcept { return m_range; }
        constexpr NodePos newLength() const noexcept { return m_newLength; }

        constexpr std::int64_t delta() const noexcept {
            return static_cast<std::int64_t>(m_newLength) - static_cast<std::int64_t>(m_range.length());
        }

        constexpr bool touches(const TextChangeRange& other) const noexcept {
            return m_range.start <= other.m_range.end && other.m_range.start <= m_range.end;
        }

        static constexpr TextChangeRange merge(const TextChangeRange& a, const TextChangeRange& b) {
            const Range merged {
                .start = std::min(a.m_range.start, b.m_range.start),
                .end = std::max(a.m_range.end, b.m_range.end)
            };

            // Merge changed length cross changes.
            // For example, [10, 12)->3 and [12, 15)->0 touch, so so they merge to [10->15)->3.
            // The deltars are 1 and -3 respectively, and 5 + (1 - 3) = 3.
            const std::int64_t len = static_cast<std::int64_t>(merged.length()) + a.delta() + b.delta();
            return TextChangeRange{merged, static_cast<NodePos>(len)};
        }

    private:
        shared::Range<NodePos> m_range;
        NodePos m_newLength = 0;
    };

    // A collection of sorted, disjoint changes, all expressed in old text coordinates.
    class NormalizedChangeCollection {
    public:
        NormalizedChangeCollection() = default;

        explicit NormalizedChangeCollection(std::span<const TextChangeRange> changes)
            : m_changes(changes.begin(), changes.end())
        {
            normalize();
        }

        explicit NormalizedChangeCollection(std::vector<TextChangeRange> changes)
            : m_changes(std::move(changes))
        {
            normalize();
        }

        template <std::invocable<const TextChangeRange &> F>
        NormalizedChangeCollection transform(F &&func) const {
            std::vector<TextChangeRange> out;
            out.reserve(m_changes.size());

            for (const auto& change : m_changes) {
                out.push_back(std::forward<F>(func)(change));
            }

            return NormalizedChangeCollection(std::move(out));
        }

        std::size_t size() const noexcept { return m_changes.size(); }
        bool empty() const noexcept { return m_changes.empty(); }

        const TextChangeRange &operator[](std::size_t i) const noexcept { return m_changes[i]; }
        auto begin() const noexcept { return m_changes.begin(); }
        auto end() const noexcept { return m_changes.end(); }

    private:
        void normalize();

        std::vector<TextChangeRange> m_changes;
    };

    class TextChangeComposer {
    public:
        TextChangeComposer() = default;

        void apply(NodePos start, NodePos end, NodePos newLength);

        std::size_t size() const noexcept { return m_changes.size(); }
        bool empty() const noexcept { return m_changes.empty(); }

        NormalizedChangeCollection normalizedChanges() const;

    private:
        struct Change {
            std::int64_t oldStart;
            std::int64_t oldEnd;
            std::int64_t newLength;

            std::int64_t delta() const noexcept { return newLength - (oldEnd - oldStart); }
        };

        std::vector<Change> m_changes;
    };
} // namespace vela::parse

#endif //VELA_TEXT_CHANGE_H
