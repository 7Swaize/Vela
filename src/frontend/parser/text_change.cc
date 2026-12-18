#include <cassert>
#include <cstddef>
#include <iterator>

#include "text_change.h"

namespace vela::parse {
    void NormalizedChangeCollection::normalize() {
        if (m_changes.size() < 2) {
            return;
        }

        std::ranges::sort(m_changes, [](const TextChangeRange &a, const TextChangeRange &b) {
            return a.range().start < b.range().start;
        });

        auto out = m_changes.begin();
        for (auto i = std::next(out); i != m_changes.end(); ++i) {
            if (out->touches(*i)) {
                *out = TextChangeRange::merge(*i, *out);
            } else {
                *++out = *i;
            }
        }
        m_changes.erase(std::next(out), m_changes.end());
    }

    void TextChangeComposer::apply(const NodePos start, const NodePos end, const NodePos newLength) {
        assert(start <= end);

        const std::int64_t s = start;
        const std::int64_t e = end;
        const std::size_t n = m_changes.size();

        std::size_t a = 0;
        std::int64_t shiftBeforeA = 0;

        // Accumulation of shifts before our current change.
        while (a < n) {
            const Change &change = m_changes[a];
            if (change.oldStart + shiftBeforeA + change.newLength >= s) {
                break;
            }

            shiftBeforeA += change.delta();
            ++a;
        }

        std::size_t b = a;
        std::int64_t shiftAfterB = shiftBeforeA;

        // Accumulation of previous shifts plus shifts that overlap our current change.
        while (b < n) {
            const Change &change = m_changes[b];
            if (change.oldStart + shiftAfterB > e) {
                break;
            }

            shiftAfterB += change.delta();
            ++b;
        }

        // If our change [s, e) lies entirely in unchanged text, both endpoints are offset
        // by the same amount: 'shiftBeforeA'. This also means that 'e - s' is also the old length.
        if (a == b) {
            m_changes.insert(m_changes.begin() + static_cast<std::ptrdiff_t>(a), Change{
                .oldStart = s - shiftBeforeA,
                .oldEnd = e - shiftBeforeA,
                .newLength = static_cast<std::int64_t>(newLength)
            });
            return;
        }

        const Change &first = m_changes[a];
        const Change &last = m_changes[b - 1];

        const std::int64_t mergedCurStart = std::min(s, first.oldStart + shiftBeforeA);
        const std::int64_t mergedCurEnd = std::max(e, last.oldEnd + shiftAfterB);
        const Change merged{
            .oldStart = std::min(first.oldStart, s - shiftBeforeA),
            .oldEnd = std::max(last.oldEnd, e - shiftAfterB),
            .newLength = (mergedCurEnd - mergedCurStart) - (e - s) + static_cast<std::int64_t>(newLength),
        };

        m_changes.erase(m_changes.begin() + static_cast<std::ptrdiff_t>(a), m_changes.begin() + static_cast<std::ptrdiff_t>(b));
        m_changes.insert(m_changes.begin() + static_cast<std::ptrdiff_t>(a), merged);
    }

    NormalizedChangeCollection TextChangeComposer::normalizedChanges() const {
        std::vector<TextChangeRange> out;
        out.reserve(m_changes.size());

        for (const Change &change : m_changes) {
            out.emplace_back(
                TextChangeRange::Range{.start = static_cast<NodePos>(change.oldStart), .end = static_cast<NodePos>(change.oldEnd)},
                static_cast<NodePos>(change.newLength)
            );
        }

        return NormalizedChangeCollection(std::move(out));
    }
} // namespace vela::parse