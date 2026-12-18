#include <algorithm>
#include <cassert>

#include "blender.h"

namespace vela::parse {
    namespace {
        constexpr bool isParserFabricatedToken(const NodeKind kind) {
            return kind == NodeKind::GtGtToken;
        }
    } // namespace

    Blender::Blender(GreenLexer &lexer) : m_lexer(&lexer) { }

    Blender::Blender(GreenLexer &lexer, const SyntaxNode *oldTree, const NormalizedChangeCollection &affectedChanges)
        : m_lexer(&lexer)
    {
        if (oldTree == nullptr) {
            m_oldTreeCursor = Cursor();
        } else {
            m_oldTreeCursor = Cursor::from_root(oldTree);
            m_changes = &affectedChanges;
        }
    }

    BlendedNode Blender::readNode() const {
        Reader reader(*this);
        return reader.readNodeOrToken(false);
    }

    BlendedNode Blender::readToken() const {
        Reader reader(*this);
        return reader.readNodeOrToken(true);
    }

    NormalizedChangeCollection Blender::affectedRanges(const SyntaxNode &oldTree, const NormalizedChangeCollection &changes) {
        return changes.transform([&](const TextChangeRange &range) -> TextChangeRange {
            return extendToAffectedRange(oldTree, range);
        });
    }

    TextChangeRange Blender::extendToAffectedRange(const SyntaxNode& oldTree, const TextChangeRange &change) {
        constexpr int kMaxLookahead = 1;

        const NodePos fullWidth = oldTree.fullWidth();
        if (fullWidth == 0) {
            return change;
        }

        // If change it at end of tree, clamp it back.
        NodePos start = std::min(change.range().start, fullWidth - 1);

        for (int i = 0; start > 0 && i <= kMaxLookahead;) {
            const SyntaxToken *token = oldTree.findToken(start);
            assert(token != nullptr && "this shouldn't happen");

            // Step back into previous token if it exists.
            start = token->position() > 0 ? token->position() - 1 : 0;

            if (token->fullWidth() > 0) {
                ++i;
            }
        }

        const TextChangeRange::Range range{ .start = start, .end = change.range().end };
        const NodePos newLength = change.newLength() + (change.range().start - start);
        return TextChangeRange{range, newLength};
    }

    Blender::Cursor Blender::Cursor::moveToParent() const noexcept {
        return Cursor(nodeOrToken()->parent());
    }

    Blender::Cursor Blender::Cursor::tryFindNextNonZeroWidthOrIsEndOfFileSibling() const noexcept {
        const SyntaxNode *parent = m_nodeOrToken->parent();
        if (parent == nullptr) {
            return Cursor();
        }

        for (int i = m_nodeOrToken->indexInParent() + 1; i < parent->slotCount(); ++i) {
            const SyntaxElement *sibling = parent->child(i);
            if (sibling != nullptr && isNonZeroWidthOrIsEndOfFile(sibling)) {
                return Cursor(sibling);
            }
        }

        return Cursor();
    }

    Blender::Cursor Blender::Cursor::moveToNextSibling(Cursor cursor) const noexcept {
        while (cursor.m_nodeOrToken != nullptr) {
            if (Cursor next = cursor.tryFindNextNonZeroWidthOrIsEndOfFileSibling(); next.m_nodeOrToken != nullptr) {
                return next;
            }

            cursor = cursor.moveToParent();
        }

        return Cursor();
    }

    Blender::Cursor Blender::Cursor::moveToFirstChild() const noexcept {
        assert(m_nodeOrToken != nullptr && m_nodeOrToken->isNode() && "only nodes have children");
        const SyntaxNode *node = static_cast<const SyntaxNode *>(m_nodeOrToken);

        for (int i = 0; i < node->slotCount(); ++i) {
            const SyntaxElement *child = node->child(i);
            if (child != nullptr && isNonZeroWidthOrIsEndOfFile(child)) {
                return Cursor(child);
            }
        }

        return Cursor();
    }

    Blender::Cursor Blender::Cursor::moveToFirstToken() const noexcept {
        Cursor cursor = *this;

        if (!cursor.isFinished()) {
            while (cursor.m_nodeOrToken != nullptr && !cursor.m_nodeOrToken->isToken()) {
                cursor = cursor.moveToFirstChild();
            }
        }

        return cursor;
    }

    BlendedNode Blender::Reader::readNodeOrToken(const bool asToken) {
        while (true) {
            if (m_oldTreeCursor.isFinished()) {
                return readNewToken();
            }

            // If we are further ahead in the new text (change delta is negative), we keep
            // skipping tokens until we catch up. Our approach also skips whole nodes if they are
            // shorter than 'm_changeDelta'. This is an optimization mentioned here: https://github.com/dotnet/roslyn/blob/main/src/Compilers/CSharp/Portable/Parser/Blender.Reader.cs
            //
            // If we are further ahead in the old text (change delta is positive), we read tokens
            // to sync up with the old text. This can happen when skipping over portions of the old tree
            // that overlapped with changes.
            if (m_changeDelta < 0) {
                skipOldElement();
            } else if (m_changeDelta > 0) {
                return readNewToken();
            } else {
                if (std::optional<BlendedNode> blended = tryReuse(asToken); blended.has_value()) {
                    return *std::move(blended);
                }

                // Couldn't take it. Break a node down to its first child, or skip a token, and try again.
                if (m_oldTreeCursor.nodeOrToken()->isNode()) {
                    m_oldTreeCursor = m_oldTreeCursor.moveToFirstChild();
                } else {
                    skipCurrent(m_oldTreeCursor.nodeOrToken());
                }
            }
        }
    }

    void Blender::Reader::skipOldElement() {
        assert(!m_oldTreeCursor.isFinished());
        assert(m_changeDelta < 0);

        const NodePos deficit = static_cast<NodePos>(-m_changeDelta);

        // Greedily take the largest element (preferably a node) that is smaller than the change delta.
        while (m_oldTreeCursor.nodeOrToken()->isNode()) {
            const SyntaxElement *node = m_oldTreeCursor.nodeOrToken();
            if (node->fullWidth() <= deficit && !intersectsCurrentChange(node)) {
                skipCurrent(node);
                return;
            }

            Cursor child = m_oldTreeCursor.moveToFirstChild();
            if (child.nodeOrToken() == nullptr) {
                break;
            }
            m_oldTreeCursor = child;
        }

        skipCurrent(m_oldTreeCursor.nodeOrToken());
    }

    void Blender::Reader::skipCurrent(const SyntaxElement *nodeOrToken) {
        m_changeDelta += nodeOrToken->fullWidth();
        m_oldTreeCursor = m_oldTreeCursor.moveToNextSibling(m_oldTreeCursor);
        skipPastChanges();
    }

    void Blender::Reader::skipPastChanges() {
        if (m_oldTreeCursor.nodeOrToken() == nullptr) {
            return;
        }

        const NodePos oldPosition = m_oldTreeCursor.nodeOrToken()->position();
        while (m_currChange <= m_changes->size() && oldPosition >= m_changes->operator[](m_currChange).range().end) {
            m_changeDelta += m_changes->operator[](m_currChange).delta();
            ++m_currChange;
        }
    }

    BlendedNode Blender::Reader::readNewToken() {
        assert(m_changeDelta > 0 || m_oldTreeCursor.isFinished());

        GreenRef<const GreenToken> token = m_lexer->lexAt(m_newPosition);
        const NodePos width = token->width();

        m_newPosition += width;
        m_changeDelta -= width;
        skipPastChanges();

        return createBlendedNode(nullptr, std::move(token));
    }

    std::optional<BlendedNode> Blender::Reader::tryReuse(const bool asToken) {
        if (asToken) {
            m_oldTreeCursor = m_oldTreeCursor.moveToFirstToken();
        }

        const SyntaxElement *curr = m_oldTreeCursor.nodeOrToken();
        if (curr == nullptr || !canReuse(curr)) {
            return std::nullopt;
        }

        m_newPosition += curr->fullWidth();
        m_oldTreeCursor = m_oldTreeCursor.moveToNextSibling(m_oldTreeCursor);

        return curr->isNode()
            ? createBlendedNode(static_cast<const SyntaxNode *>(curr), nullptr)
            : createBlendedNode(nullptr, GreenRef(static_cast<const GreenToken *>(curr->green())));
    }

    bool Blender::Reader::intersectsCurrentChange(const SyntaxElement *nodeOrToken) const {
        if (m_currChange >= m_changes->size()) {
            return false;
        }

        // Touching boundaries counts as intersection.
        return nodeOrToken->fullSpan().intersects(m_changes->operator[](m_currChange).range());
    }

    bool Blender::Reader::canReuse(const SyntaxElement *nodeOrToken) const {
        const GreenNode *green = nodeOrToken->green();

        // The only non-error or valid-for-reuse 0-width token that exists is the EofToken.
        if (nodeOrToken->fullWidth() == 0) {
            return false;
        }

        // Obviously, if it intersects a change we cannot use it.
        if (intersectsCurrentChange(nodeOrToken)) {
            return false;
        }

        // Nodes with diagnostics can't be reused.
        if (green->containsDiagnostics()
            || (green->isToken() && green->containsSkippedText()
                && nodeOrToken->parent() != nullptr && nodeOrToken->parent()->containsDiagnostics()))
        {
            return false;
        }

        // Parser fabricated tokens are not reusable.
        if (green->isToken() && isParserFabricatedToken(green->kind())) {
            return false;
        }

        return true;
    }

    BlendedNode Blender::Reader::createBlendedNode(const SyntaxNode *node, GreenRef<const GreenToken> token) const {
        return BlendedNode{
            .node = node,
            .token = std::move(token),
            .blender = Blender(m_lexer, m_oldTreeCursor, m_changes, m_currChange, m_changeDelta, m_newPosition)
        };
    }
} // namespace vela::parse