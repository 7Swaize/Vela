#ifndef VELA_GREEN_LEX_H
#define VELA_GREEN_LEX_H

#include <vector>

#include "lex.h"
#include "../backend/select.h"
#include "../../source_buffer.h"
#include "../../syntax/green/green_node_fwds.h"

namespace vela::lex {
    class GreenLexer {
    public:
        explicit GreenLexer(shared::FileSourceBuffer<backend::SimdWord> &src)
            : m_src(src), m_underlyingLexer(Lexer{src}) { }

        std::vector<parse::GreenToken> lex() const;
        std::vector<parse::GreenToken> lex_subset(LexPos start, LexPos end) const;

    private:
        shared::FileSourceBuffer<backend::SimdWord> &m_src;
        Lexer m_underlyingLexer;
    };
}

#endif //VELA_GREEN_LEX_H
