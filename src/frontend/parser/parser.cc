#include "parser.h"

namespace vela::parse {
    NodeKind Parser::currentKind() const {
        return m_blender.readToken().token->kind();
    }

    GreenRef<const GreenToken> Parser::eatToken() {
        BlendedNode blended = m_blender.readToken();
        m_blender = std::move(blended.blender);
        return std::move(blended.token);
    }

    GreenRef<const GreenToken> Parser::tryEatToken(NodeKind kind) {
        BlendedNode blended = m_blender.readToken();
        if (blended.token->kind() != kind) {
            return nullptr;
        }

        m_blender = std::move(blended.blender);
        return std::move(blended.token);
    }

    GreenRef<const GreenToken> Parser::expectEatToken(NodeKind kind) {
        if (GreenRef<const GreenToken> ref = tryEatToken(kind); ref != nullptr) {
            return ref;
        }

        return m_tokenFactory.createMissing(kind);
    }
} // namespace vela::parse