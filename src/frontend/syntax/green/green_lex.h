#ifndef VELA_GREEN_LEX_H
#define VELA_GREEN_LEX_H

#include <cstddef>
#include <string_view>
#include <vector>

#include "frontend/source_buffer.h"
#include "frontend/syntax/green/green_node_fwds.h"
#include "frontend/syntax/green/green_token_factory.h"
#include "frontend/syntax/green/green_node_factory.h"
#include "lexer/backend/select.h"
#include "lexer/lex.h"

namespace vela::parse {
    // This is not technically a lexer; it's just an intermediate between lexer-produced tokens and GreenTokens). That's why
    // it doesn't exist as part of the 'lexer' lib. Such a split also removes any dependencies on 'syntax' from the lexer.
    //
    // The parser (and the Blender) consume tokens one at a time through 'lexAt', like Roslyn's on-demand lexer.
    // Underneath, we lex a whole chunk with the SIMD lexer and keep only the raw tokens (8 bytes each). GreenTokens are
    // materialized lazily, only for the tokens that are actually requested, and memoized until the next refill.
    //
    // Trivia attachment rules follow Roslyn:
    //      - trailing trivia: everything after the token on the same line, up to and including the first end-of-line
    //      - leading trivia: everything else before the token
    //      - eof token: takes all remaining trivia as leading trivia
    // For specifics, see ref: https://github.com/gafter/Toy-Incremental-Parser/blob/main/README.md#trivia-attachment-rules
    class GreenLexer {
    public:
        GreenLexer(shared::FileSourceBuffer<lex::backend::SimdWord> &src,
                   GreenTokenFactory &tokenFactory,
                   GreenNodeFactory &nodeFactory)
            : m_underlyingLexer(lex::Lexer{src}), m_tokenFactory(tokenFactory), m_nodeFactory(nodeFactory) { }

        GreenLexer(const GreenLexer &) = delete;
        GreenLexer &operator=(const GreenLexer &) = delete;
        GreenLexer(GreenLexer &&) = default;
        GreenLexer &operator=(GreenLexer &&) = delete;

        const lex::Lexer &underlyingLexer() const noexcept { return m_underlyingLexer; }
        NodePos textLength() const noexcept { return static_cast<NodePos>(m_underlyingLexer.src().rawSize()); }

        GreenRef<const GreenToken> lexAt(NodePos pos);
        std::vector<GreenRef<const GreenToken>> lexAll();

    private:
        using RawIndex = std::uint32_t;

        static constexpr NodePos kMinChunkSize = 1024;
        static constexpr NodePos kMaxChunkSizeForSequentialReads = 64 * 1024;

        struct Entry {
            NodePos fullStart;
            NodePos tokenStart;
            NodePos tokenEnd;
            NodePos fullEnd;
            RawIndex leadRaw;
            RawIndex tokRaw;
        };

        void refill(NodePos pos, NodePos chunk);
        void layout(NodePos chunkEnd);

        bool isEol(RawIndex rawIndex) const;

        GreenRef<const GreenToken> materialize(std::size_t entryIndex) const;
        GreenRef<const GreenNode> buildTrivia(RawIndex rawIndex, NodePos from, NodePos to) const;

        std::string_view textOf(NodePos start, NodePos end) const;

        template <typename F>
        void forEachTriviaPiece(RawIndex rawIndex, NodePos from, NodePos to, F &&emit) const;

        lex::Lexer m_underlyingLexer;
        GreenTokenFactory &m_tokenFactory;
        GreenNodeFactory &m_nodeFactory;

        NodePos m_chunk = kMinChunkSize;

        std::vector<lex::Token> m_raw;
        std::vector<NodePos> m_rawAbsoluteStarts;
        std::vector<Entry> m_entries;

        NodePos m_winStart = 0;
        std::size_t m_trusted = 0;
    };
} // namespace vela::parse

#endif //VELA_GREEN_LEX_H
