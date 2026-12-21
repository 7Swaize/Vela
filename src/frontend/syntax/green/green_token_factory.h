#ifndef VELA_GREEN_TOKEN_FACTORY_H
#define VELA_GREEN_TOKEN_FACTORY_H

#include <array>
#include <cassert>
#include <string_view>
#include <vector>

#include "green_node.h"
#include "frontend/diagnostic.h"
#include "frontend/lexer/token.h"
#include "shared/string_intern.h"

namespace vela::parse {
    constexpr NodeKind toNodeKind(const lex::TokenKind kind) noexcept {
        switch (kind) {
#define X(Name, Str) case lex::TokenKind::Name: return NodeKind::Name##Token;
            VELA_CORE_TOKEN_KINDS(X)
#undef X
            default:
                return NodeKind::UndefinedSyntax;
        }
    }

    inline constexpr lex::TokenKind kFirstFixedLexKind = lex::TokenKind::KwComptime;
    inline constexpr lex::TokenKind kLastFixedLexKind = lex::TokenKind::FatArrow;
    inline constexpr NodeKind kFirstFixedKind = NodeKind::KwComptimeToken;
    inline constexpr NodeKind kLastFixedKind = NodeKind::FatArrowToken;
    inline constexpr std::size_t kFixedKindCount =
        static_cast<std::size_t>(kLastFixedKind) - static_cast<std::size_t>(kFirstFixedKind) + 1;

    static_assert(
        static_cast<std::size_t>(kLastFixedLexKind) - static_cast<std::size_t>(kFirstFixedLexKind) + 1 == kFixedKindCount,
        "lexer and node fixed-token ranges drifted apart"
    );

    class GreenTokenFactory {
    public:
        explicit GreenTokenFactory(shared::StringInterner &interner);

        GreenTokenFactory(const GreenTokenFactory &) = delete;
        GreenTokenFactory &operator=(const GreenTokenFactory &) = delete;
        GreenTokenFactory(GreenTokenFactory &&) = default;
        GreenTokenFactory &operator=(GreenTokenFactory &&) = delete;

        GreenRef<const GreenToken> fixed(NodeKind kind,
                                         const GreenNode *leading = nullptr,
                                         const GreenNode *trailing = nullptr,
                                         std::vector<Diagnostic *> diagnostics = {}) const
        {
            const std::size_t slot = slotIndexOf(kind);

            if (diagnostics.empty() && leading == nullptr) {
                if (trailing == nullptr) {
                    return m_bare[slot];
                }

                if (trailing == m_space.get()) {
                    return m_trailingSpace[slot];
                }

                if (trailing == m_lf.get()) {
                    return m_trailingLf[slot];
                }
            }

            return GreenToken::create(
                kind, m_text[slot], GreenRef(leading), GreenRef(trailing), std::move(diagnostics)
            );
        }

        GreenRef<const GreenToken> withText(NodeKind kind,
                                            std::string_view text,
                                            const GreenNode *leading = nullptr,
                                            const GreenNode *trailing = nullptr,
                                            std::vector<Diagnostic *> diagnostics = {}) const
        {
            return GreenToken::create(
                kind, m_interner.intern(text), GreenRef(leading), GreenRef(trailing), std::move(diagnostics)
            );
        }

        GreenRef<const GreenTrivia> trivia(const NodeKind kind, const std::string_view text) const {
            if (kind == NodeKind::SpacesTrivia && text == " ") {
                return m_space;
            }

            if (kind == NodeKind::TabsTrivia && text == "\t") {
                return m_tab;
            }

            if (kind == NodeKind::NewlineTrivia && text == "\n") {
                return m_lf;
            }

            return GreenTrivia::create(kind, text);
        }

        GreenRef<const GreenToken> createMissing(NodeKind expectedKind) {
            if (isFixed(expectedKind)) {
                return m_missingBare[slotIndexOf(expectedKind)];
            }

            if (expectedKind == NodeKind::IdentifierToken) {
                return m_missingIdentifierTokenWithNoTrivia;
            }

            return GreenToken::createMissing(expectedKind);
        }

    private:
        static constexpr bool isFixed(const NodeKind kind) {
            return kind >= kFirstFixedKind && kind <= kLastFixedKind;
        }

        static std::size_t slotIndexOf(NodeKind kind) noexcept {
            assert(isFixed(kind));
            return static_cast<std::size_t>(kind) - static_cast<std::size_t>(kFirstFixedKind);
        }

        shared::StringInterner &m_interner;

        GreenRef<const GreenTrivia> m_space;
        GreenRef<const GreenTrivia> m_tab;
        GreenRef<const GreenTrivia> m_lf;

        GreenRef<const GreenToken> m_missingIdentifierTokenWithNoTrivia;

        std::array<shared::InternedString, kFixedKindCount> m_text;
        std::array<GreenRef<const GreenToken>, kFixedKindCount> m_bare;
        std::array<GreenRef<const GreenToken>, kFixedKindCount> m_missingBare;

        // TODO: Look into the frequency of tokens that have leading tabs or spaces and one trailing space.
        // These are the first words of a new line. We already have an 'm_trailingLf' cache; if it's shown
        // that there is benefit (i.e. frequency is high enough), we should implement such a cache.
        //
        // We could also cache keyword tokens. But, we would have to think a bit more with this. Keyword "for" tokens
        // for example, could be the first token on the newline, so they have trailing and leading trivia. But, they
        // could also be after a "comptime" statement, and therefore, would only have trailing trivia. Really, this
        // would be best for statements that have a uniform appearence.
        //
        // I asked Claude to analyze the frequency of these situations on the current state of this repository.
        // Measured by applying the trivia attachment rules to Vela's own C++ sources (47k tokens).
        //
        //                                         Vela (C++)
        //   Keywords/punctuation (fixed text)     65%
        //   Identifiers                           31%
        //   Trailing trivia: none/space/LF        59%/30%/10%
        //   Trailing trivia: anything else        0.8%
        //   Leading trivia: none/indent/list      91%/7%/2%
        //   Tokens served by the token arrays     59%
        //   Allocations avoided (tokens+trivia)   72%
        std::array<GreenRef<const GreenToken>, kFixedKindCount> m_trailingSpace;
        std::array<GreenRef<const GreenToken>, kFixedKindCount> m_trailingLf;
    };
} // namespace vela::parse

#endif //VELA_GREEN_TOKEN_FACTORY_H
