#include "syntax_node_concrete.h"
#include "syntax_tree.h"
#include "green/green_nonterminals.h"

namespace vela::parse {
    // ReSharper disable once CppPassValueParameterByConstReference
    SyntaxTree::SyntaxTree(GreenRef<const GreenCompilationUnitSyntax> greenRoot, std::shared_ptr<shared::StringInterner> interner)
        : m_greenRoot(std::move(greenRoot)), m_interner(std::move(interner)) { }

    std::span<Diagnostic *> SyntaxTree::diagnostics() const { return m_greenRoot->diagnostics(); }

    const CompilationUnitSyntax *SyntaxTree::root() {
        if (m_root == nullptr) {
            m_root = alloc_node<CompilationUnitSyntax>(SyntaxElementAllocArgs {
                .green = m_greenRoot.get(),
                .parent = nullptr,
                .tree = this,
                .position = 0,
                .index = 0,
                .slots = m_greenRoot->slotCount()
            });
        }

        return m_root;
    }

    template <RequiresSyntaxNode T>
    const T *SyntaxTree::alloc_node(const SyntaxElementAllocArgs &args) {
        // This won't have any effect on locality, since in most cases these will be allocated side-by-side in memory.
        // Worst case they are in different internal chunks in the alloctor. But that's still fine.
        const std::span<const SyntaxElement *> slots =
            m_arena.make_array_fill<const SyntaxElement *>(static_cast<std::size_t>(args.green->slotCount()), nullptr);

        return m_arena.make<T>(args.green, args.parent, args.tree, args.position, args.index, slots.data());
    }

    const SyntaxToken *SyntaxTree::alloc_token(const SyntaxElementAllocArgs &args) {
        return m_arena.make<SyntaxToken>(args.green, args.parent, args.position, args.index);
    }

    // This macro is a cheat to allow us to explictly create template instantiations of all node types that meet
    // the 'RequiresSyntaxNode' concept. We are doing this explicit instantation since 'alloc_node' depends on
    // SyntaxNode implementation defined in 'syntax_node.h'. This cannot be included directly in the 'syntax_tree.h'
    // header since it creates recursive issues with other files. Therefore, 'alloc_node' must be defined here.
    // It's kind of hacky, but it works. (This is also why we don't define it in as a publicly usable macro).
#define VELA_MEETS_REQUIREMENT_REQUIRES_SYNTAX_NODE(X)  \
    X(ListSyntax)                                       \
    X(SeparatedListSyntax)                              \
    VELA_NONTERMINAL_SYNTAX_NODE_KINDS(X)               \

#define VELA_INSTANTIATE_ALLOC(Name) \
    template const Name *SyntaxTree::alloc_node<Name>(const SyntaxElementAllocArgs &);
        VELA_MEETS_REQUIREMENT_REQUIRES_SYNTAX_NODE(VELA_INSTANTIATE_ALLOC);
#undef VELA_INSTANTIATE_ALLOC

} // namespace vela::parse