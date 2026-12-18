#include "green_token_factory.h"

namespace vela::parse {
    GreenTokenFactory::GreenTokenFactory(shared::StringInterner &interner) : m_interner(interner) {
        m_space = shared::make_intrusive<GreenTrivia>(NodeKind::SpacesTrivia, " ");
        m_tab = shared::make_intrusive<GreenTrivia>(NodeKind::TabsTrivia, "\t");
        m_lf = shared::make_intrusive<GreenTrivia>(NodeKind::NewlineTrivia, "\n");

        for (std::size_t i = static_cast<std::size_t>(kFirstFixedLexKind); i <= static_cast<std::size_t>(kLastFixedLexKind); ++i) {
            const lex::TokenKind lexKind = static_cast<lex::TokenKind>(i);
            const NodeKind kind = toNodeKind(lexKind);
            const std::size_t slot = slotIndexOf(kind);

            const shared::InternedString text = m_interner.intern(lex::to_string(lexKind));
            m_text[slot] = text;
            m_bare[slot] = shared::make_intrusive<GreenToken>(kind, text);
            m_trailingSpace[slot] = shared::make_intrusive<GreenToken>(kind, text, nullptr, m_space);
            m_trailingLf[slot] = shared::make_intrusive<GreenToken>(kind, text, nullptr, m_lf);
        }
    }
} // namespace vela::parse