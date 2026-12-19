#ifndef VELA_PARSER_H
#define VELA_PARSER_H

#include <type_traits>

#include "blender.h"
#include "frontend/syntax/green/green_lex.h"
#include "frontend/syntax/green/green_node.h"
#include "frontend/syntax/green/green_node_factory.h"
#include "frontend/syntax/green/green_nonterminals.h"
#include "frontend/syntax/green/green_token_factory.h"
#include "shared/helpers.h"
#include "shared/intrusive_ptr.h"

namespace vela::parse {
    class Parser {
    public:
        Parser(GreenLexer &lexer, GreenTokenFactory &tokenFactory, GreenNodeFactory &nodeFactory, Blender &m_blender)
            : m_lexer(lexer), m_tokenFactory(tokenFactory), m_nodeFactory(nodeFactory), m_blender(m_blender) { }

        GreenRef<const GreenCompilationUnitSyntax> parseCompilationUnitSyntax();

    private:
        template <typename T> requires std::is_base_of_v<GreenNode, T>
        GreenRef<const T> handleStackLimitExceededFailure(NodePos pos, GreenRef<const T> ref) {
            // TODO: complete
            (void)(pos);
            return ref;
        }

        template <typename T, typename FParse, typename FEmpty>
            requires std::is_base_of_v<GreenNode, T> &&
                std::is_invocable_r_v<GreenRef<const T>, FParse> &&
                std::is_invocable_r_v<GreenRef<const T>, FEmpty>
        GreenRef<const T> parseWithStackGuard(FParse &&parse, FEmpty &&makeEmpty) {
            if (!shared::sufficient_stack_space_remains()) {
                handleStackLimitExceededFailure(m_blender.newPosition(), std::forward<FEmpty>(makeEmpty)());
            }

            return std::forward<FParse>(parse)();
        }

        GreenRef<const GreenToken> eatToken();
        GreenRef<const GreenToken> expectEatToken(NodeKind kind);
        GreenRef<const GreenToken> tryEatToken(NodeKind kind);

        GreenRef<const GreenCompilationUnitSyntax> parseCompilationUnitSyntaxCore();

        GreenLexer &m_lexer;
        GreenTokenFactory &m_tokenFactory;
        GreenNodeFactory &m_nodeFactory;
        Blender &m_blender;
    };
} // namespace vela::parse

#endif //VELA_PARSER_H
