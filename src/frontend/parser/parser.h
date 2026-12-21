#ifndef VELA_PARSER_H
#define VELA_PARSER_H

#include <type_traits>

#include "blender.h"
#include "frontend/syntax/green/green_node.h"
#include "frontend/syntax/green/green_node_factory.h"
#include "frontend/syntax/green/green_nonterminals.h"
#include "frontend/syntax/green/green_token_factory.h"
#include "shared/helpers.h"
#include "shared/intrusive_ptr.h"

namespace vela::parse {
    class Parser {
    public:
        Parser(GreenTokenFactory &tokenFactory, GreenNodeFactory &nodeFactory, Blender blender)
            : m_tokenFactory(tokenFactory), m_nodeFactory(nodeFactory), m_blender(blender) { }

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
                return handleStackLimitExceededFailure(m_blender.newPosition(), std::forward<FEmpty>(makeEmpty)());
            }

            return std::forward<FParse>(parse)();
        }

        template <typename T, typename FPred>
            requires std::is_base_of_v<GreenNode, T> &&
                std::is_invocable_r_v<bool, FPred, const SyntaxNode *>
        GreenRef<const T> tryReuse(const NodeKind kind, FPred &&rule) {
            BlendedNode blended = m_blender.readNode();
            if (blended.node == nullptr || blended.node->kind() != kind) {
                return nullptr;
            }

            if (!std::forward<FPred>(rule)(blended.node)) {
                return nullptr;
            }

            GreenRef<const T> ref = static_cast<const T *>(blended.node->green());
            m_blender = std::move(blended.blender);
            return ref;
        }

        NodeKind currentKind() const;

        GreenRef<const GreenToken> eatToken();
        GreenRef<const GreenToken> expectEatToken(NodeKind kind);
        GreenRef<const GreenToken> tryEatToken(NodeKind kind);

        GreenTokenFactory &m_tokenFactory;
        GreenNodeFactory &m_nodeFactory;
        Blender m_blender;
    };
} // namespace vela::parse

#endif //VELA_PARSER_H
