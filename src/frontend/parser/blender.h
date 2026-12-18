#ifndef VELA_BLENDER_H
#define VELA_BLENDER_H

#include <cstddef>
#include <optional>

#include "text_change.h"
#include "frontend/syntax/green/green_node_fwds.h"
#include "frontend/syntax/green/green_lex.h"
#include "shared/helpers.h"
#include "syntax/syntax_node.h"

namespace vela::parse {
    struct BlendedNode;

    class Blender {
    public:
        explicit Blender(GreenLexer &lexer);

        Blender(GreenLexer &lexer, const SyntaxNode *oldTree, const NormalizedChangeCollection &affectedChanges);

        static NormalizedChangeCollection affectedRanges(const SyntaxNode &oldTree, const NormalizedChangeCollection &changes);

        // Largest reusable node at current position, or a new token.
        BlendedNode readNode() const;

        // An old token if reusable, otherwise a new one.
        BlendedNode readToken() const;

        NodePos newPosition() const noexcept { return m_newPosition; }

    private:
        class Cursor {
        public:
            Cursor() noexcept = default;

            explicit Cursor(const SyntaxElement *nodeOrToken) noexcept
                : m_nodeOrToken(nodeOrToken) { }

            static Cursor from_root(const SyntaxNode *node) noexcept {
                return Cursor(node);
            }

            const SyntaxElement *nodeOrToken() const noexcept {
                return m_nodeOrToken;
            }

            bool isFinished() const noexcept {
                return m_nodeOrToken == nullptr ||
                    m_nodeOrToken->kind() == NodeKind::EofToken ||
                    m_nodeOrToken->kind() == NodeKind::UndefinedSyntax;
            }

            Cursor moveToNextSibling(Cursor cursor) const noexcept;
            Cursor moveToFirstChild() const noexcept;
            Cursor moveToFirstToken() const noexcept;

        private:
            static bool isNonZeroWidthOrIsEndOfFile(const SyntaxElement *element) {
                return element->kind() == NodeKind::EofToken || element->fullWidth() != 0;
            }

            Cursor moveToParent() const noexcept;
            Cursor tryFindNextNonZeroWidthOrIsEndOfFileSibling() const noexcept;

            const SyntaxElement *m_nodeOrToken = nullptr;
        };

        class Reader {
        public:
            explicit Reader(const Blender &blender)
                : m_lexer(blender.m_lexer), m_oldTreeCursor(blender.m_oldTreeCursor), m_changes(blender.m_changes),
                  m_currChange(blender.m_currChange), m_changeDelta(blender.m_changeDelta), m_newPosition(blender.m_newPosition) { }

            BlendedNode readNodeOrToken(bool asToken);

        private:
            void skipOldElement();
            void skipCurrent(const SyntaxElement *nodeOrToken);
            void skipPastChanges();

            BlendedNode readNewToken();
            std::optional<BlendedNode> tryReuse(bool asToken);

            bool intersectsCurrentChange(const SyntaxElement *nodeOrToken) const;
            bool canReuse(const SyntaxElement *nodeOrToken) const;

            BlendedNode createBlendedNode(const SyntaxNode *node, GreenRef<const GreenToken> token) const;

            GreenLexer *m_lexer;
            Cursor m_oldTreeCursor;
            const NormalizedChangeCollection *m_changes;
            std::size_t m_currChange = 0;

            std::int64_t m_changeDelta;
            NodePos m_newPosition;
        };

    private:
        Blender(GreenLexer *lexer,
                Cursor oldTreeCursor,
                const NormalizedChangeCollection *changes,
                std::size_t currChange,
                std::int64_t changeDelta,
                NodePos newPosition)
            : m_lexer(lexer), m_oldTreeCursor(oldTreeCursor), m_changes(changes),
              m_currChange(currChange), m_changeDelta(changeDelta), m_newPosition(newPosition) { }

        static TextChangeRange extendToAffectedRange(const SyntaxNode& oldTree, const TextChangeRange &change);

        static const NormalizedChangeCollection kNoChanges;

        GreenLexer *m_lexer;
        Cursor m_oldTreeCursor;

        const NormalizedChangeCollection *m_changes = &kNoChanges;
        std::size_t m_currChange = 0;

        // Given 'NodePos' is a uint32_t, this is a 'std::int64_t' to accommodate for such a change difference.
        // However, it is impractical in most cases. The only one of which really exists when we
        // are lexing a completely new file, where we continuously increment the delta.
        std::int64_t m_changeDelta = 0; // old position - new position
        NodePos m_newPosition = 0;
    };

    struct BlendedNode {
        const SyntaxNode *node = nullptr;
        GreenRef<const GreenToken> token = nullptr;
        Blender blender;

        const GreenNode *green() const noexcept {
            return node != nullptr ? node->green() : static_cast<const GreenNode *>(token.get());
        }
    };
} // namespace vela::parse

#endif //VELA_BLENDER_H
