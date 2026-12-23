#include <algorithm>
#include <cassert>
#include <limits>

#include "green_lex.h"

namespace vela::parse {
    namespace {
        constexpr bool isFixedKind(const NodeKind kind) noexcept {
            return kind >= kFirstFixedKind && kind <= kLastFixedKind;
        }

        constexpr NodeKind triviaNodeKind(const lex::TokenKind kind) noexcept {
            switch (kind) {
                case lex::TokenKind::SpaceTrivia: return NodeKind::SpacesTrivia;
                case lex::TokenKind::TabTrivia: return NodeKind::TabsTrivia;
                case lex::TokenKind::CommentTrivia: return NodeKind::CommentTrivia;
                case lex::TokenKind::MultilineCommentTrivia: return NodeKind::MultilineCommentTrivia;
                case lex::TokenKind::NewlineTrivia:
                case lex::TokenKind::CarriageReturnTrivia: return NodeKind::NewlineTrivia;
                default:
                    assert(false && "not a trivia kind");
                    return NodeKind::UndefinedSyntax;
            }
        }
    } // namespace

    std::string_view GreenLexer::textOf(const NodePos start, const NodePos end) const {
        return { reinterpret_cast<const char*>(m_underlyingLexer.src().data() + start), end - start };
    }

    GreenRef<const GreenToken> GreenLexer::lexAt(const NodePos pos) {
        if (m_trusted > 0) {
            const auto first = m_entries.begin();
            const auto last = m_entries.begin() + static_cast<std::ptrdiff_t>(m_trusted);
            const auto it = std::lower_bound(
                first, last, pos,
                [](const Entry &e, NodePos p) -> bool { return e.fullStart < p; }
            );

            if (it != last && it->fullStart == pos) {
                return materialize(static_cast<std::size_t>(it - first));
            }

            // Case 1 (Streaming):
            //      The caller has consumed every trusted token and is asking for the very next one.
            //      This is sequential reading: either a full re-lex of a (essentially) new file, or a very long change.
            //      In such a case, we can double the size of the lex window each time. The benefit of this
            //      technique is obvious: fewer calls to `Lexer::lex_subset` means we pay its per-call setup
            //      overhead less often. A 1 MB parse needs about 6 doublings to reach 64K, then roughly
            //      one refill per 64K.
            //
            // Case 2 (Jumping):
            //      The next request is somewhere other than where the last trusted entry ended. This typically
            //      happens in the context of having many small changes (incremental re-parse). There's no point
            //      in lexing large 64 KB chunks, since most if it will get thrown away. Therefore, we just reset
            //      the chunk size to its minimum.
            const bool continuing = pos == m_entries[m_trusted - 1].fullEnd;
            m_chunk = continuing ? std::min<NodePos>(m_chunk * 2, kMaxChunkSizeForSequentialReads) : kMinChunkSize;
        } else {
            m_chunk = kMinChunkSize;
        }

        constexpr NodePos NODE_POS_MAX = std::numeric_limits<NodePos>::max();

        // A single token may have a very large span. Consider block-commenting out a whole source file.
        // The multiline comment token might span tens or hundreds of KB. Therefore, we must double the lex
        // size until at least one entry is trusted; reaching EOF always trusts everything (nothing exists past EOF).
        for (NodePos chunk = m_chunk; ; chunk = chunk > (NODE_POS_MAX >> 1) ? NODE_POS_MAX : chunk * 2) {
            refill(pos, chunk);

            if (m_trusted > 0) {
                break;
            }
        }

        assert(m_entries.front().fullStart == pos);
        return materialize(0);
    }

    std::vector<GreenRef<const GreenToken>> GreenLexer::lexAll() {
        refill(0, textLength());

        std::vector<GreenRef<const GreenToken>> ret{};
        ret.reserve(m_entries.size());
        for (std::size_t i = 0; i < m_entries.size(); ++i) {
            ret.push_back(materialize(i));
        }

        return ret;
    }

    void GreenLexer::refill(const NodePos pos, const NodePos chunk) {
        assert(pos <= textLength());

        const NodePos end = std::min(pos + chunk, textLength());
        m_raw = m_underlyingLexer.lexSubset(pos, end);

        m_rawAbsoluteStarts.clear();
        if (const std::size_t n = m_raw.size(); n > m_rawAbsoluteStarts.capacity()) {
            // With this, we maintain both the upfront sizing and geometric growth. 'reserve(n)' alone
            // allocates exactly n, so a high-water mark that increasing by a token or two
            // would cost a new allocation every time.
            m_rawAbsoluteStarts.reserve(std::max(n, m_rawAbsoluteStarts.capacity() * 2));
        }

        NodePos currPos = pos;
        for (const lex::Token &tok: m_raw) {
            m_rawAbsoluteStarts.push_back(currPos);
            currPos += tok.width;
        }

        m_winStart = pos;
        layout(end);
    }

    void GreenLexer::layout(const NodePos chunkEnd) {
        assert(!m_raw.empty() && "at minimum, a token from the subset lex or an EOF token should exist");
        assert(m_raw.size() <= std::numeric_limits<RawIndex>::max());

        m_entries.clear();

        const auto rawCount = static_cast<RawIndex>(m_raw.size());
        const NodePos streamEnd = m_rawAbsoluteStarts[rawCount - 1] + m_raw[rawCount - 1].width;
        const uint8_t *bytes = m_underlyingLexer.src().data();

        const auto eolEnd = [&](const NodePos p) -> NodePos {
            return bytes[p] == '\r' && p + 1 < streamEnd && bytes[p + 1] == '\n' ? p + 2 : p + 1;
        };

        RawIndex i = 0;
        NodePos curr = m_winStart;

        while (i < rawCount) {
            const NodePos fullStart = curr;
            RawIndex leadRaw = i;

            RawIndex tokIdx = i;
            while (tokIdx < rawCount && lex::is_trivia(m_raw[tokIdx].kind)) {
                ++tokIdx;
            }

            // No actual token to bind trivia to, so we have to lex more.
            if (tokIdx == rawCount) {
                break;
            }

            const NodePos tokenStart = m_rawAbsoluteStarts[tokIdx];
            const NodePos tokenEnd = tokenStart + m_raw[tokIdx].width;
            if (tokenStart == fullStart) {
                leadRaw = tokIdx;
            }

            NodePos fullEnd = tokenEnd;
            RawIndex next = tokIdx + 1;

            if (m_raw[tokIdx].kind != lex::TokenKind::Eof) {
                for (RawIndex j = tokIdx + 1; j < rawCount && lex::is_trivia(m_raw[j].kind); ++j) {
                    if (isEol(j)) {
                        fullEnd = eolEnd(m_rawAbsoluteStarts[j]);
                        break;
                    }
                    fullEnd = m_rawAbsoluteStarts[j] + m_raw[j].width;
                }

                while (next < rawCount && m_raw[next].width > 0
                    && m_rawAbsoluteStarts[next] + m_raw[next].width <= fullEnd)
                {
                    ++next;
                }
            }

            m_entries.push_back(Entry{
                .fullStart = fullStart,
                .tokenStart = tokenStart,
                .tokenEnd = tokenEnd,
                .fullEnd = fullEnd,
                .leadRaw = leadRaw,
                .tokRaw = tokIdx,
            });

            curr = fullEnd;
            i = next;
        }

        // If we are at EOF all entries are trusted since nothing exists past EOF
        if (chunkEnd == textLength()) {
            m_trusted = m_entries.size();
            return;
        }

        // Our lexer has a max lookahead for 2 characters. Therefore, anything that ends within that boundary
        // might be invalid and cannot be trusted. This also handles the problem of splicing the last token.
        // If the lexer chopped off a token in the end, it will run to `chunkEnd` and thus will not be trusted.
        std::size_t trusted = 0;
        while (trusted < m_entries.size() && m_entries[trusted].fullEnd + lex::Lexer::kMaxLexerLookahead <= chunkEnd) {
            ++trusted;
        }
        m_trusted = trusted;
    }

    bool GreenLexer::isEol(const RawIndex rawIndex) const {
        const lex::TokenKind kind = m_raw[rawIndex].kind;
        return kind == lex::TokenKind::NewlineTrivia || kind == lex::TokenKind::CarriageReturnTrivia;
    }

    GreenRef<const GreenToken> GreenLexer::materialize(std::size_t entryIndex) const {
        const Entry &entry = m_entries[entryIndex];
        const lex::TokenKind rawKind = m_raw[entry.tokRaw].kind;

        GreenRef<const GreenNode> leading = entry.fullStart < entry.tokenStart
            ? buildTrivia(entry.tokRaw, entry.fullStart, entry.tokenStart)
            : nullptr;

        GreenRef<const GreenNode> trailing = entry.tokenEnd < entry.fullEnd
            ? buildTrivia(entry.tokRaw + 1, entry.tokenEnd, entry.fullEnd)
            : nullptr;

        const NodeKind kind = toNodeKind(rawKind);
        assert(kind != NodeKind::UndefinedSyntax);

        GreenRef<const GreenToken> token = isFixedKind(kind)
            ? m_tokenFactory.fixed(kind, leading.get(), trailing.get())
            : m_tokenFactory.withText(kind, textOf(entry.tokenStart, entry.tokenEnd), leading.get(), trailing.get());

        assert(token->fullWidth() == entry.fullEnd - entry.fullStart);
        return token;
    }

    GreenRef<const GreenNode> GreenLexer::buildTrivia(const RawIndex rawIndex, const NodePos from, const NodePos to) const {
        std::vector<GreenRef<const GreenNode>> pieces;
        forEachTriviaPiece(rawIndex, from, to, [&](const NodeKind kind, const NodePos start, const NodePos end) {
            pieces.emplace_back(m_tokenFactory.trivia(kind, textOf(start, end)));
        });

        if (pieces.size() == 1) {
            return std::move(pieces.front());
        }

        return m_nodeFactory.makeList(NodeKind::ListSyntax, pieces);
    }

    template <typename F>
    void GreenLexer::forEachTriviaPiece(RawIndex rawIndex, const NodePos from, const NodePos to, F &&emit) const {
        const uint8_t *bytes = m_underlyingLexer.src().data();
        NodePos pos = from;

        while (pos < to) {
            assert(rawIndex < m_raw.size());
            const NodePos rawEnd = m_rawAbsoluteStarts[rawIndex] + m_raw[rawIndex].width;

            if (pos >= rawEnd) {
                ++rawIndex;
                continue;
            }

            const lex::TokenKind kind = m_raw[rawIndex].kind;
            assert(lex::is_trivia(kind));

            // Split newline chunks into individual tokens. Combine carriage-return-line-feed blocks into one 'NewLineTrivia' token.
            if (isEol(rawIndex)) {
                const NodePos len = bytes[pos] == '\r' && pos + 1 < to && bytes[pos + 1] == '\n' ? 2 : 1;
                std::forward<F>(emit)(NodeKind::NewlineTrivia, pos, pos + len);
                pos += len;
                continue;
            }

            // Otherwise, just create a token normally.
            const NodePos pieceEnd = std::min(rawEnd, to);
            std::forward<F>(emit)(triviaNodeKind(kind), pos, pieceEnd);
            pos = pieceEnd;
        }
    }
} // namespace vela::parse