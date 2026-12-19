#ifndef VELA_LEX_H
#define VELA_LEX_H

#include <vector>

#include "token.h"
#include "backend/select.h"
#include "frontend/source_buffer.h"

namespace vela::lex {
    class Lexer {
    public:
        explicit Lexer(shared::FileSourceBuffer<backend::SimdWord> &src) : m_src(src) { }

        std::vector<Token> lex() const;
        std::vector<Token> lexSubset(LexPos start, LexPos end) const;

        shared::FileSourceBuffer<backend::SimdWord> &src() const noexcept { return m_src; }

        // Lexing the '...' token requires lookahead of 2 tokens.
        static constexpr int kMaxLexerLookahead = 2;

    private:
        shared::FileSourceBuffer<backend::SimdWord>& m_src;
    };
} // namespace vela::lex

#endif // VELA_LEX_H
