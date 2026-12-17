#ifndef VELA_GREEN_LEX_H
#define VELA_GREEN_LEX_H

#include <span>
#include <vector>

#include "frontend/source_buffer.h"
#include "frontend/syntax/green/green_node_fwds.h"
#include "frontend/syntax/green/green_token_factory.h"
#include "frontend/syntax/green/green_node_factory.h"
#include "lexer/lex.h"
#include "lexer/backend/select.h"

namespace vela::parse {
    // This is not technically a lexer; it's just an intermediate between lexer-produced tokens and GreenTokens). That's why
    // it doesn't exist as part of the 'lexer' lib. Such a split also removes any dependencies on 'syntax' from the lexer.
    class GreenLexer {
    public:
        GreenLexer(shared::FileSourceBuffer<lex::backend::SimdWord> &src,
                   GreenTokenFactory &tokenFactory,
                   GreenNodeFactory &nodeFactory)
            : m_underlyingLexer(lex::Lexer{src}), m_tokenFactory(tokenFactory), m_nodeFactory(nodeFactory) { }

        const lex::Lexer &underlyingLexer() const noexcept { return m_underlyingLexer; }

        std::vector<GreenRef<const GreenToken>> lex() const;
        std::vector<GreenRef<const GreenToken>> lex_subset(lex::LexPos start, lex::LexPos end) const;

    private:
        std::vector<GreenRef<const GreenToken>> build(std::span<const lex::Token> raw, const uint8_t *src, lex::LexPos length) const;

        lex::Lexer m_underlyingLexer;
        GreenTokenFactory &m_tokenFactory;
        GreenNodeFactory &m_nodeFactory;
    };
} // namespace vela::parse

#endif //VELA_GREEN_LEX_H
