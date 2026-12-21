#include "green_token_factory.h"

namespace vela::parse {
    GreenTokenFactory::GreenTokenFactory(shared::StringInterner &interner) : m_interner(interner) {
        m_space = GreenTrivia::create(NodeKind::SpacesTrivia, " ");
        m_tab = GreenTrivia::create(NodeKind::TabsTrivia, "\t");
        m_lf = GreenTrivia::create(NodeKind::NewlineTrivia, "\n");

        m_missingIdentifierTokenWithNoTrivia = GreenToken::createMissing(NodeKind::IdentifierToken);

        for (std::size_t i = static_cast<std::size_t>(kFirstFixedLexKind); i <= static_cast<std::size_t>(kLastFixedLexKind); ++i) {
            const lex::TokenKind lexKind = static_cast<lex::TokenKind>(i);
            const NodeKind kind = toNodeKind(lexKind);
            const std::size_t slot = slotIndexOf(kind);

            const shared::InternedString text = m_interner.intern(lex::to_string(lexKind));
            m_text[slot] = text;
            m_bare[slot] = GreenToken::create(kind, text);
            m_missingBare[slot] = GreenToken::createMissing(kind);
            m_trailingSpace[slot] = GreenToken::create(kind, text, nullptr, m_space);
            m_trailingLf[slot] = GreenToken::create(kind, text, nullptr, m_lf);
        }
    }
} // namespace vela::parse