#include "green_lex.h"

namespace vela::lex {
    using TokenList = std::vector<parse::GreenRef<const parse::GreenToken>>;

    TokenList GreenLexer::lex() const {
        const std::vector<Token> raw = m_underlyingLexer.lex();
        const auto &src = m_underlyingLexer.src();

        return build(raw, src.data(), static_cast<LexPos>(src.rawSize()));
    }

    TokenList GreenLexer::lex_subset(LexPos start, LexPos end) const {
        const std::vector<Token> raw = m_underlyingLexer.lex_subset(start, end);
        const auto &src = m_underlyingLexer.src();

        return build(raw, src.data() + start, end - start);
    }
} // namespace vela::lex