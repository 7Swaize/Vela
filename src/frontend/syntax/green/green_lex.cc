#include "green_lex.h"

namespace vela::parse {
    using TokenList = std::vector<GreenRef<const GreenToken>>;

    TokenList GreenLexer::lex() const {
        const std::vector<lex::Token> raw = m_underlyingLexer.lex();
        const auto &src = m_underlyingLexer.src();

        return build(raw, src.data(), static_cast<lex::LexPos>(src.rawSize()));
    }

    TokenList GreenLexer::lex_subset(lex::LexPos start, lex::LexPos end) const {
        const std::vector<lex::Token> raw = m_underlyingLexer.lex_subset(start, end);
        const auto &src = m_underlyingLexer.src();

        return build(raw, src.data() + start, end - start);
    }
} // namespace vela::parse