#ifndef VELA_GREEN_LEX_H
#define VELA_GREEN_LEX_H

#include <span>
#include <vector>

#include "lex.h"
#include "backend/select.h"
#include "frontend/source_buffer.h"
#include "frontend/syntax/green/green_node_fwds.h"
#include "frontend/syntax/green/green_token_factory.h"
#include "frontend/syntax/green/green_node_factory.h"

namespace vela::lex {
    class GreenLexer {
    public:
        GreenLexer(shared::FileSourceBuffer<backend::SimdWord> &src,
                   parse::GreenTokenFactory &tokenFactory,
                   parse::GreenNodeFactory &nodeFactory)
            : m_underlyingLexer(Lexer{src}), m_tokenFactory(tokenFactory), m_nodeFactory(nodeFactory) { }

        Lexer &underlyingLexer() noexcept { return m_underlyingLexer; }

        std::vector<parse::GreenRef<const parse::GreenToken>> lex() const;
        std::vector<parse::GreenRef<const parse::GreenToken>> lex_subset(LexPos start, LexPos end) const;

    private:
        std::vector<parse::GreenRef<const parse::GreenToken>> build(std::span<const Token> raw, const uint8_t *src, LexPos length) const;

        Lexer m_underlyingLexer;
        parse::GreenTokenFactory &m_tokenFactory;
        parse::GreenNodeFactory &m_nodeFactory;
    };
}

#endif //VELA_GREEN_LEX_H
