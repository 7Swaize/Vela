#ifndef VELA_REFERENCE_LEXER_H
#define VELA_REFERENCE_LEXER_H

// NOTE: THIS LEXER IS COMPLETELY AI GENERAED

// Behavior the reference defines (edit HERE when the language spec changes):
//   * Tokens carry only a width (no start/end). The stream is gap-free: the widths of all tokens
//     (trivia included) sum to the source length, so a token's start is the sum of the widths before it.
//   * Whitespace is trivia and IS tokenized. A maximal run of one repeated byte becomes one token:
//       ' ' -> SpaceTrivia, '\t' -> TabTrivia, '\n' -> NewlineTrivia, '\r' -> CarriageReturnTrivia.
//     Runs of different whitespace bytes are separate tokens (so "\r\n" is two tokens).
//   * Line comment: "//" up to, but not including, the next '\n' (or EOF) -> CommentTrivia.
//       A '\r' before the '\n' is part of the comment. The '\n' is its own NewlineTrivia.
//   * Block comment: "/*" through the first "*/" that starts after the opening "/*" -> MultilineCommentTrivia.
//       "/*/" does not close itself and "/**/" does. Block comments do not nest.
//       Unterminated -> MultilineCommentTrivia running to EOF (the diagnostic is reported separately).
//   * Comment bodies are opaque: quotes, operators and invalid bytes inside them are not lexed.
//     Comment markers inside a string are string content.
//   * A lone '/' (not followed by '/' or '*') is Slash.
//   * Identifier / keyword: [A-Za-z_][A-Za-z0-9_]*, keyword if it matches a Kw* entry.
//   * Number: a maximal run of [A-Za-z0-9_] that starts with a digit.
//       - all digits                      -> IntLiteral
//       - digits '.' digits (all digits)  -> FloatLiteral ("1." is Int then Dot)
//       - anything else ("12ab", "1.5x")  -> Error spanning the whole word
//   * String: '"' ... '"'. A backslash inside a string escapes the next byte.
//       Newlines are allowed. Unterminated -> Error from the opening quote to EOF.
//   * Two-byte operators: == != <= >= << && || -> => ::
//       ">>" is NOT an operator here: each '>' is lexed on its own as Gt, so ">>" is Gt Gt
//       and ">>>" is Gt Gt Gt. The parser fabricates GtGt from adjacent Gt tokens where it
//       needs one (e.g. an expression shift), which keeps closing nested templates
//       ("A<B<C>>") trivial since the lexer never has to split a token.
//       If an operator is immediately followed by another operator
//       (e.g. "===", "<<<", "&&&", "->=", "<=>", ":::"), the entire byte sequence is an error,
//       and lexing resumes at the end of the malformed operator block.
//       Since '>' only pairs with a following '=', ">>=" is Gt then GtEq, and "->>" and "=>>"
//       are Arrow then Gt and FatArrow then Gt (the second '>' is a lone Gt, not an operator pair).
//       "::" is ColonColon and takes part in the chain rule like every other pair, so ":::" is a single Error
//       (not Colon ColonColon or ColonColon Colon), while "::=", "->::" and "::->" are fine ("::=" is ColonColon
//       then Assign). A lone ':' is Colon, and ': :' is Colon, SpaceTrivia, Colon. A lone '?' is Qmark.
//       "->" is Arrow. "=>" is FatArrow. A lone '-' (not followed by '>') is Minus, and a lone '>' is Gt, so "- >" is
//       Minus, SpaceTrivia, Gt and "-->" is Minus then Arrow.
//   * "..." is DotDotDot, ".." is DotDot and a lone "." is Dot. Matching is greedy and left to right, so
//       "...." is DotDotDot then Dot and "....." is DotDotDot then DotDot. Dots are not part of the
//       operator chain rule above ("...==" is DotDotDot then EqEq, "..=>" is DotDot then FatArrow), and a
//       number does not absorb them ("1..." is IntLiteral then DotDotDot, "1..2" is Int, DotDot, Int).
//   * Single-byte tokens come from VELA_SINGLE_CHAR_TOKENS. This includes '$' (Dollar), which is never
//       part of an operator pair or a word, so it always ends an identifier or number and stands alone.
//   * Any other byte ('@', '#', '`', '\'', '\\' outside a string, NUL, bytes >= 0x80, ...)
//       is a one-byte Error token.
//   * The stream always ends with a zero-width Eof.

#include <string_view>
#include <unordered_map>
#include <vector>

#include "frontend/lexer/token.h"

namespace vela::unittests::lex {
    using namespace vela::lex;

    inline bool is_alpha(const unsigned char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
    }

    inline bool is_digit(const unsigned char c) {
        return c >= '0' && c <= '9';
    }

    inline bool is_word(const unsigned char c) {
        return is_alpha(c) || is_digit(c);
    }

    inline bool is_space(const unsigned char c) {
        return c == ' ' || c == '\t' || c == '\r' || c == '\n';
    }

    inline TokenKind whitespace_kind(const unsigned char c) {
        switch (c) {
            case ' ': return TokenKind::SpaceTrivia;
            case '\t': return TokenKind::TabTrivia;
            case '\n': return TokenKind::NewlineTrivia;
            default: return TokenKind::CarriageReturnTrivia; // '\r'
        }
    }

    inline bool is_trivia(const TokenKind k) {
        switch (k) {
#define X(name, str) case TokenKind::name:
            VELA_TRIVIA_TOKEN_KINDS(X)
#undef X
                return true;
            default:
                return false;
        }
    }

    inline TokenKind keyword_or_ident(const std::string_view word) {
        static const std::unordered_map<std::string_view, TokenKind> kKeywords = [] {
            std::unordered_map<std::string_view, TokenKind> m;
#define X(name, str)                                         \
    if (std::string_view(#name).starts_with("Kw")) {         \
        m.emplace(std::string_view(str), TokenKind::name);   \
    }
            VELA_CORE_TOKEN_KINDS(X)
#undef X
            return m;
        }();

        const auto it = kKeywords.find(word);
        return it == kKeywords.end() ? TokenKind::Identifier : it->second;
    }

    inline bool is_operator_pair_at(const std::string_view s, const size_t i) {
        if (i + 1 >= s.size()) return false;
        const char a = s[i], b = s[i + 1];
        return ((a == '=' || a == '<' || a == '>' || a == '!') && b == '=')
               || (a == '&' && b == '&')
               || (a == '|' && b == '|')
               || (a == '<' && b == '<')
               || (a == '-' && b == '>')
               || (a == '=' && b == '>')
               || (a == ':' && b == ':');
    }

    inline TokenKind operator_kind(const char a, const char b) {
        if (a == '&') return TokenKind::AmpAmp;
        if (a == '|') return TokenKind::PipePipe;
        if (a == '=') return b == '=' ? TokenKind::EqEq : TokenKind::FatArrow; // b == '>' otherwise
        if (a == '!') return TokenKind::ExclEq;
        if (a == '-') return TokenKind::Arrow; // is_operator_pair_at guarantees b == '>'
        if (a == '<') return b == '<' ? TokenKind::LtLt : TokenKind::LtEq;
        if (a == ':') return TokenKind::ColonColon; // is_operator_pair_at guarantees b == ':'
        return TokenKind::GtEq; // a == '>'
    }

    inline TokenKind single_kind(const unsigned char c) {
        switch (c) {
#define X(ch, kind) \
    case ch:        \
        return TokenKind::kind;
            VELA_SINGLE_CHAR_TOKENS(X)
#undef X
            default:
                return TokenKind::Error;
        }
    }

    inline std::vector<Token> lex_from_reference(const std::string_view s) {
        std::vector<Token> out;
        const auto n = static_cast<LexPos>(s.size());
        LexPos i = 0;

        // Emits a token covering [from, to).
        const auto emit = [&out](const LexPos from, const LexPos to, const TokenKind kind) {
            out.push_back({to - from, kind});
        };

        while (i < n) {
            const auto c = static_cast<unsigned char>(s[i]);

            if (is_space(c)) {
                LexPos j = i + 1;
                while (j < n && s[j] == s[i]) ++j;
                emit(i, j, whitespace_kind(c));
                i = j;
                continue;
            }

            if (c == '/' && i + 1 < n && s[i + 1] == '/') {
                LexPos j = i + 2;
                while (j < n && s[j] != '\n') ++j;
                emit(i, j, TokenKind::CommentTrivia);
                i = j;
                continue;
            }

            if (c == '/' && i + 1 < n && s[i + 1] == '*') {
                LexPos j = i + 2; // the opening "/*" can't double as the closing "*/"
                while (j < n && !(s[j] == '*' && j + 1 < n && s[j + 1] == '/')) ++j;
                j = j < n ? j + 2 : n;
                emit(i, j, TokenKind::MultilineCommentTrivia);
                i = j;
                continue;
            }

            if (c == '"') {
                LexPos j = i + 1;
                bool closed = false;
                while (j < n) {
                    if (s[j] == '\\') {
                        j += 2; // skip the escaped byte (may run past the end)
                    } else if (s[j] == '"') {
                        closed = true;
                        break;
                    } else {
                        ++j;
                    }
                }
                if (closed) {
                    emit(i, j + 1, TokenKind::StringLiteral);
                    i = j + 1;
                } else {
                    emit(i, n, TokenKind::Error);
                    i = n;
                }
                continue;
            }

            if (is_word(c)) {
                LexPos j = i;
                while (j < n && is_word(static_cast<unsigned char>(s[j]))) ++j;

                if (!is_digit(c)) {
                    emit(i, j, keyword_or_ident(s.substr(i, j - i)));
                    i = j;
                    continue;
                }

                bool all_digits = true;
                for (LexPos k = i; k < j; ++k) {
                    all_digits &= is_digit(static_cast<unsigned char>(s[k]));
                }

                if (all_digits && j + 1 < n && s[j] == '.' && is_digit(static_cast<unsigned char>(s[j + 1]))) {
                    LexPos k = j + 1;
                    while (k < n && is_word(static_cast<unsigned char>(s[k]))) ++k;
                    bool frac_digits = true;
                    for (LexPos m = j + 1; m < k; ++m) {
                        frac_digits &= is_digit(static_cast<unsigned char>(s[m]));
                    }
                    emit(i, k, frac_digits ? TokenKind::FloatLiteral : TokenKind::Error);
                    i = k;
                } else {
                    emit(i, j, all_digits ? TokenKind::IntLiteral : TokenKind::Error);
                    i = j;
                }
                continue;
            }

            if (c == '.' && i + 2 < n && s[i + 1] == '.' && s[i + 2] == '.') {
                emit(i, i + 3, TokenKind::DotDotDot);
                i += 3;
                continue;
            }

            if (c == '.' && i + 1 < n && s[i + 1] == '.') {
                emit(i, i + 2, TokenKind::DotDot);
                i += 2;
                continue;
            }

            if (is_operator_pair_at(s, i)) {
                if (is_operator_pair_at(s, i + 1)) {
                    LexPos j = i + 1;
                    while (is_operator_pair_at(s, j)) {
                        ++j;
                    }
                    emit(i, ++j, TokenKind::Error);
                    i = j;
                } else {
                    emit(i, i + 2, operator_kind(s[i], s[i + 1]));
                    i += 2;
                }
                continue;
            }

            emit(i, i + 1, single_kind(c));
            ++i;
        }

        out.push_back({0, TokenKind::Eof});
        return out;
    }
} // namspace vela::unittests:lex

#endif // VELA_REFERENCE_LEXER_H