#ifndef VELA_SYNTAX_TREE_H
#define VELA_SYNTAX_TREE_H

#include <memory>
#include <span>

#include "diagnostic.h"
#include "syntax_node_fwds.h"
#include "green/green_node_fwds.h"
#include "shared/allocators.h"
#include "shared/string_intern.h"

namespace vela::parse {
    struct SyntaxElementAllocArgs {
        const GreenNode *green;
        const SyntaxNode *parent;
        const SyntaxTree *tree;
        NodePos position;
        int index;
        int slots;
    };

    class SyntaxTree {
    public:
        // Only the SyntaxTree needs to store a GreenRef<T> to a GreenNode. Since red nodes cannot outlive
        // the syntax tree (and thus cannot outlive the compilation), we are guaranteed that holding just
        // the root will keep everything we need alive. Avoiding a GreenRef<T> on every red node also allows
        // for trivial destruction within the memory arena (i.e. a GreenRef<T> member prevents trival destruction).
        SyntaxTree(GreenRef<const GreenCompilationUnitSyntax> greenRoot, std::shared_ptr<shared::StringInterner> interner);

        SyntaxTree(const SyntaxTree &) = delete;
        SyntaxTree &operator=(const SyntaxTree &) = delete;
        SyntaxTree(SyntaxTree &&) = delete;
        SyntaxTree &operator=(SyntaxTree &&) = delete;

        template <RequiresSyntaxNode T>
        const T *alloc_node(const SyntaxElementAllocArgs &args);

        const SyntaxToken *alloc_token(const SyntaxElementAllocArgs &args);

        const GreenCompilationUnitSyntax *greenRoot() const { return m_greenRoot.get(); }
        const shared::StringInterner *interner() const { return m_interner.get(); }
        const CompilationUnitSyntax *root();

        std::span<Diagnostic *> diagnostics() const;

    private:
        GreenRef<const GreenCompilationUnitSyntax> m_greenRoot;
        const CompilationUnitSyntax *m_root = nullptr;
        shared::ArenaAllocator m_arena;

        // Interner must persist across multiple syntax trees, therefore, we use a shared ptr.
        std::shared_ptr<shared::StringInterner> m_interner;
    };
} // namespace vela::parse

#endif //VELA_SYNTAX_TREE_H
