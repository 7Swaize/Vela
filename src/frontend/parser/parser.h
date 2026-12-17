#ifndef VELA_PARSER_H
#define VELA_PARSER_H

#include <span>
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
        template <typename T, typename... Args> requires std::is_base_of_v<GreenNode, T>
        GreenRef<const T> makeNonterminal(Args&&... args) const {
            return m_nodeFactory.create(std::forward<Args>(args)...);
        }

        template <typename T, typename F>
            requires std::is_base_of_v<GreenNode, T> &&
                std::is_invocable_v<GreenRef<const T>, F, std::span<const GreenRef<const GreenNode>>>
        GreenRef<const T> makeNonterminal(F &&f, std::span<const GreenRef<const GreenNode>> children) const {
            return m_nodeFactory.create(std::forward<F>(f), children);
        }

        template <typename T> requires std::is_base_of_v<GreenNode, T>
        GreenRef<const T> handleStackLimitExceededFailure(NodePos pos, GreenRef<const T> ref) {

        }

        template <typename T, typename FParse, typename FEmpty>
            requires std::is_base_of_v<GreenNode, T> &&
                std::is_invocable_r_v<GreenRef<const T>, FParse> &&
                std::is_invocable_r_v<GreenRef<const T>, FEmpty>
        GreenRef<const T> parseWithStackGuard(FParse &&parse, FEmpty &&makeEmpty) {
            if (!shared::sufficient_stack_space_remains()) {
                handleStackLimitExceededFailure(_, std::forward<FEmpty>(makeEmpty)());
            }

            return parse();
        }

        GreenLexer &m_lexer;
        GreenTokenFactory &m_tokenFactory;
        GreenNodeFactory &m_nodeFactory;
        Blender &m_blender;
    };
} // namespace vela::parse

#endif //VELA_PARSER_H
