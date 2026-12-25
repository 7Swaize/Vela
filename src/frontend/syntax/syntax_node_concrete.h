#ifndef VELA_SYNTAX_NODE_CONCRETE_H
#define VELA_SYNTAX_NODE_CONCRETE_H

#include "syntax_node.h"
#include "syntax_node_fwds.h"

#define VELA_SYNTAX_NODE_CTOR(Name, Base)                                               \
    Name(const GreenNode *green, const SyntaxNode *parent, const SyntaxTree *tree,      \
         const NodePos position, const int index, const SyntaxElement **slots)     \
            : Base(green, parent, tree, position, index, slots) { }

namespace vela::parse {
    class MemberDeclarationSyntax : public SyntaxNode {
    protected:
        VELA_SYNTAX_NODE_CTOR(MemberDeclarationSyntax, SyntaxNode)
    };

    class StatementSyntax : public SyntaxNode {
    protected:
        VELA_SYNTAX_NODE_CTOR(StatementSyntax, SyntaxNode)
    };

    class ExpressionSyntax : public SyntaxNode {
    protected:
        VELA_SYNTAX_NODE_CTOR(ExpressionSyntax, SyntaxNode)
    };

    class TypeSyntax : public ExpressionSyntax {
    protected:
        VELA_SYNTAX_NODE_CTOR(TypeSyntax, ExpressionSyntax);
    };

    class PredefinedTypeSyntax final : public TypeSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(PredefinedTypeSyntax, TypeSyntax);

        const SyntaxToken *type() const { return getRequiredNode<SyntaxToken>(0); }
    };

    class IdentifierNameSyntax final : public TypeSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(IdentifierNameSyntax, TypeSyntax);

        const SyntaxToken *identifier() const { return getRequiredNode<SyntaxToken>(0); }
    };

    class ArrayTypeSyntax final : public TypeSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(ArrayTypeSyntax, TypeSyntax);

        const TypeSyntax *elementType() const { return getRequiredNode<TypeSyntax>(0); }
        const SyntaxToken *lbracket() const { return getRequiredNode<SyntaxToken>(1); }
        const SyntaxToken *rbracket() const { return getRequiredNode<SyntaxToken>(2); }
    };

    class LiteralExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(LiteralExpressionSyntax, ExpressionSyntax);

        const SyntaxToken *literal() const { return getRequiredNode<SyntaxToken>(0); }
    };

    class ThisExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(ThisExpressionSyntax, ExpressionSyntax);

        const SyntaxToken *kwThis() const { return getRequiredNode<SyntaxToken>(0); }
    };

    class PrefixUnaryExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(PrefixUnaryExpressionSyntax, ExpressionSyntax);

        const SyntaxToken *op() const { return getRequiredNode<SyntaxToken>(0); }
        const ExpressionSyntax *operand() const { return getRequiredNode<ExpressionSyntax>(1); }
    };

    class PostfixUnaryExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(PostfixUnaryExpressionSyntax, ExpressionSyntax);

        const SyntaxToken *op() const { return getRequiredNode<SyntaxToken>(0); }
        const ExpressionSyntax *operand() const { return getRequiredNode<ExpressionSyntax>(1); }
    };

    class BinaryExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(BinaryExpressionSyntax, ExpressionSyntax);

        const ExpressionSyntax *lhs() const { return getRequiredNode<ExpressionSyntax>(0); }
        const SyntaxToken *op() const { return getRequiredNode<SyntaxToken>(1); }
        const ExpressionSyntax *rhs() const { return getRequiredNode<ExpressionSyntax>(2); }
    };

    class ConditionalExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(ConditionalExpressionSyntax, ExpressionSyntax);

        const ExpressionSyntax *condition() const { return getRequiredNode<ExpressionSyntax>(0); }
        const SyntaxToken *qmark() const { return getRequiredNode<SyntaxToken>(1); }
        const ExpressionSyntax *whenTrue() const { return getRequiredNode<ExpressionSyntax>(2); }
        const SyntaxToken *colon() const { return getRequiredNode<SyntaxToken>(3); }
        const ExpressionSyntax *whenFalse() const { return getRequiredNode<ExpressionSyntax>(4); }
    };

    class AssignmentExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(AssignmentExpressionSyntax, ExpressionSyntax);

        const ExpressionSyntax *lhs() const { return getRequiredNode<ExpressionSyntax>(0); }
        const SyntaxToken *op() const { return getRequiredNode<SyntaxToken>(1); }
        const ExpressionSyntax *rhs() const { return getRequiredNode<ExpressionSyntax>(2); }
    };

    class InvocationExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(InvocationExpressionSyntax, ExpressionSyntax);

        const ExpressionSyntax *callee() const { return getRequiredNode<ExpressionSyntax>(0); }
        const SyntaxToken *lparen() const { return getRequiredNode<SyntaxToken>(1); }
        SeparatedSyntaxList<ExpressionSyntax> arguments() const {
            return SeparatedSyntaxList<ExpressionSyntax>(getOptionalNode<SeparatedListSyntax>(2));
        }
        const SyntaxToken *rparen() const { return getRequiredNode<SyntaxToken>(3); }
    };

    class ElementAccessExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(ElementAccessExpressionSyntax, ExpressionSyntax);

        const ExpressionSyntax *target() const { return getRequiredNode<ExpressionSyntax>(0); }
        const SyntaxToken *lbracket() const { return getRequiredNode<SyntaxToken>(1); }
        const ExpressionSyntax *index() const { return getRequiredNode<ExpressionSyntax>(2); }
        const SyntaxToken *rbracket() const { return getRequiredNode<SyntaxToken>(3); }
    };

    class InitializerExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(InitializerExpressionSyntax, ExpressionSyntax);

        const SyntaxToken *lbrace() const { return getRequiredNode<SyntaxToken>(0); }
        SeparatedSyntaxList<ExpressionSyntax> expressions() const {
            return SeparatedSyntaxList<ExpressionSyntax>(getOptionalNode<SeparatedListSyntax>(1));
        }
        const SyntaxToken *rbrace() const { return getRequiredNode<SyntaxToken>(2); }
    };

    // scopedName initializer
    // 'new' scopedName initializer
    // 'new' scopedName '(' arguments? ')' initializer?
    class ObjectCreationExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(ObjectCreationExpressionSyntax, ExpressionSyntax);

        const SyntaxToken *kwNew() const { return getOptionalNode<SyntaxToken>(0); }
        const TypeSyntax *targetType() const { return getRequiredNode<TypeSyntax>(1); }
        const SyntaxToken *lparen() const { return getOptionalNode<SyntaxToken>(2); }
        SeparatedSyntaxList<ExpressionSyntax> arguments() const {
            return SeparatedSyntaxList<ExpressionSyntax>(getOptionalNode<SeparatedListSyntax>(3));
        }
        const SyntaxToken *rparen() const { return getOptionalNode<SyntaxToken>(4); }
        const InitializerExpressionSyntax *initializer() const { return getOptionalNode<InitializerExpressionSyntax>(5); }
    };

    class ArrayCreationExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(ArrayCreationExpressionSyntax, ExpressionSyntax);

        const SyntaxToken *kwNew() const { return getRequiredNode<SyntaxToken>(0); }
        const TypeSyntax *targetType() const { return getRequiredNode<TypeSyntax>(1); }
        const SyntaxToken *lbracket() const { return getRequiredNode<SyntaxToken>(2); }
        const ExpressionSyntax *size() const { return getRequiredNode<ExpressionSyntax>(3); }
        const SyntaxToken *rbracket() const { return getRequiredNode<SyntaxToken>(4); }
        const InitializerExpressionSyntax *initializer() const { return getOptionalNode<InitializerExpressionSyntax>(5); }
    };

    class VariableDeclarationSyntax final : public SyntaxNode {
    public:
        VELA_SYNTAX_NODE_CTOR(VariableDeclarationSyntax, SyntaxNode);

        const TypeSyntax *type() const { return getRequiredNode<TypeSyntax>(0); }
        const SyntaxToken *ellipsis() const { return getOptionalNode<SyntaxToken>(1); }
        const SyntaxToken *identifier() const { return getRequiredNode<SyntaxToken>(2); }
        const SyntaxToken *assignmentToken() const { return getOptionalNode<SyntaxToken>(3); }
        const ExpressionSyntax *initializer() const { return getOptionalNode<ExpressionSyntax>(4); }

        bool isPack() const { return ellipsis() != nullptr; }
    };

    // '{' item* '}' — also used for type and namespace bodies, so items may be statements or declarations
    class BlockSyntax final : public StatementSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(BlockSyntax, StatementSyntax);

        const SyntaxToken *lbrace() const { return getRequiredNode<SyntaxToken>(0); }
        SyntaxList<SyntaxNode> statements() const {
            return SyntaxList<SyntaxNode>(getOptionalNode<ListSyntax>(1));
        }
        const SyntaxToken *rbrace() const { return getRequiredNode<SyntaxToken>(2); }
    };

    class LocalDeclarationStatementSyntax final : public StatementSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(LocalDeclarationStatementSyntax, StatementSyntax);

        const VariableDeclarationSyntax *declaration() const { return getRequiredNode<VariableDeclarationSyntax>(0); }
        const SyntaxToken *semicolon() const { return getRequiredNode<SyntaxToken>(1); }
    };

    class ExpressionStatementSyntax final : public StatementSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(ExpressionStatementSyntax, StatementSyntax);

        const ExpressionSyntax *expression() const { return getRequiredNode<ExpressionSyntax>(0); }
        const SyntaxToken *semicolon() const { return getRequiredNode<SyntaxToken>(1); }
    };

    class IfStatementSyntax final : public StatementSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(IfStatementSyntax, StatementSyntax);

        const SyntaxToken *kwIf() const { return getRequiredNode<SyntaxToken>(0); }
        const SyntaxToken *lparen() const { return getRequiredNode<SyntaxToken>(1); }
        const ExpressionSyntax *condition() const { return getRequiredNode<ExpressionSyntax>(2); }
        const SyntaxToken *rparen() const { return getRequiredNode<SyntaxToken>(3); }
        const StatementSyntax *statementIf() const { return getRequiredNode<StatementSyntax>(4); }
        const SyntaxToken *kwElse() const { return getOptionalNode<SyntaxToken>(5); }
        const StatementSyntax *statementElse() const { return getOptionalNode<StatementSyntax>(6); }
    };

    class WhileStatementSyntax final : public StatementSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(WhileStatementSyntax, StatementSyntax);

        const SyntaxToken *kwWhile() const { return getRequiredNode<SyntaxToken>(0); }
        const SyntaxToken *lparen() const { return getRequiredNode<SyntaxToken>(1); }
        const ExpressionSyntax *condition() const { return getRequiredNode<ExpressionSyntax>(2); }
        const SyntaxToken *rparen() const { return getRequiredNode<SyntaxToken>(3); }
        const StatementSyntax *statement() const { return getRequiredNode<StatementSyntax>(4); }
    };

    class ForStatementSyntax final : public StatementSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(ForStatementSyntax, StatementSyntax);

        const SyntaxToken *kwFor() const { return getRequiredNode<SyntaxToken>(0); }
        const SyntaxToken *lparen() const { return getRequiredNode<SyntaxToken>(1); }
        const VariableDeclarationSyntax *initializer() const { return getOptionalNode<VariableDeclarationSyntax>(2); }
        SeparatedSyntaxList<VariableDeclarationSyntax> initializers() const {
            return SeparatedSyntaxList<VariableDeclarationSyntax>(getOptionalNode<SeparatedListSyntax>(3));
        }
        const SyntaxToken *semicolon1() const { return getRequiredNode<SyntaxToken>(4); }
        const ExpressionSyntax *condition() const { return getOptionalNode<ExpressionSyntax>(5); }
        const SyntaxToken *semicolon2() const { return getRequiredNode<SyntaxToken>(6); }
        SeparatedSyntaxList<ExpressionSyntax> incrementors() const {
            return SeparatedSyntaxList<ExpressionSyntax>(getOptionalNode<SeparatedListSyntax>(7));
        }
        const SyntaxToken *rparen() const { return getRequiredNode<SyntaxToken>(8); }
        const StatementSyntax *statement() const { return getRequiredNode<StatementSyntax>(9); }
    };

    class ReturnStatementSyntax final : public StatementSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(ReturnStatementSyntax, StatementSyntax);

        const SyntaxToken *kwReturn() const { return getRequiredNode<SyntaxToken>(0); }
        const ExpressionSyntax *returnValue() const { return getOptionalNode<ExpressionSyntax>(1); }
        const SyntaxToken *semicolon() const { return getRequiredNode<SyntaxToken>(2); }
    };

    // type '...'? IDENTIFIER
    class ParameterSyntax final : public SyntaxNode {
    public:
        VELA_SYNTAX_NODE_CTOR(ParameterSyntax, SyntaxNode);

        const TypeSyntax *type() const { return getRequiredNode<TypeSyntax>(0); }
        const SyntaxToken *ellipsis() const { return getOptionalNode<SyntaxToken>(1); }
        const SyntaxToken *identifier() const { return getRequiredNode<SyntaxToken>(2); }

        bool isPack() const { return ellipsis() != nullptr; }
    };

    // type IDENTIFIER ';'
    // 'static' type IDENTIFIER ( '=' expression )? ';'
    class FieldDeclarationSyntax final : public MemberDeclarationSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(FieldDeclarationSyntax, MemberDeclarationSyntax);

        const SyntaxToken *kwStatic() const { return getOptionalNode<SyntaxToken>(0); }
        const VariableDeclarationSyntax *declaration() const { return getRequiredNode<VariableDeclarationSyntax>(1); }
        const SyntaxToken *semicolon() const { return getRequiredNode<SyntaxToken>(2); }

        bool isStatic() const { return kwStatic() != nullptr; }
    };

    // Every place that binds a type ('$T') holds a TypeVariableSyntax in its type slot. Value binders
    // ('int N') hold their type there and their name in a separate identifier slot.

    // ( type | bitwise_or ) — a trailing '...' wraps the value in a PackExpansionSyntax.
    // Types derive from ExpressionSyntax, so both shapes are an ExpressionSyntax.
    class TemplateArgumentSyntax final : public SyntaxNode {
    public:
        VELA_SYNTAX_NODE_CTOR(TemplateArgumentSyntax, SyntaxNode);

        const ExpressionSyntax *value() const { return getRequiredNode<ExpressionSyntax>(0); }
    };

    // '<' templateArg ( ',' templateArg )* '>'
    class TemplateArgumentListSyntax final : public SyntaxNode {
    public:
        VELA_SYNTAX_NODE_CTOR(TemplateArgumentListSyntax, SyntaxNode);

        const SyntaxToken *lt() const { return getRequiredNode<SyntaxToken>(0); }
        SeparatedSyntaxList<TemplateArgumentSyntax> arguments() const {
            return SeparatedSyntaxList<TemplateArgumentSyntax>(getOptionalNode<SeparatedListSyntax>(1));
        }
        const SyntaxToken *gt() const { return getRequiredNode<SyntaxToken>(2); }
    };

    // IDENTIFIER templateArgs — e.g. Vec<int, 4>, Number<T>
    class TemplateNameSyntax final : public TypeSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(TemplateNameSyntax, TypeSyntax);

        const SyntaxToken *identifier() const { return getRequiredNode<SyntaxToken>(0); }
        const TemplateArgumentListSyntax *argumentList() const { return getRequiredNode<TemplateArgumentListSyntax>(1); }
    };

    // scopedName? '$' IDENTIFIER? templateArgs? — e.g. $T, Number $T, $F<$, int>
    class TypeVariableSyntax final : public TypeSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(TypeVariableSyntax, TypeSyntax);

        const TypeSyntax *constraint() const { return getOptionalNode<TypeSyntax>(0); }
        const SyntaxToken *dollar() const { return getRequiredNode<SyntaxToken>(1); }
        const SyntaxToken *identifier() const { return getOptionalNode<SyntaxToken>(2); }
        const TemplateArgumentListSyntax *argumentList() const { return getOptionalNode<TemplateArgumentListSyntax>(3); }

        bool isTypeConstructor() const { return argumentList() != nullptr; }
    };

    // typeVariable '...'? ( '=' templateArg )?        — $T, Number $T, $Ts..., $F<$>
    // type '...'? IDENTIFIER ( '=' templateArg )?    — int N, int... Ns
    class TemplateParameterSyntax final : public SyntaxNode {
    public:
        VELA_SYNTAX_NODE_CTOR(TemplateParameterSyntax, SyntaxNode);

        // A TypeVariableSyntax for a type parameter, otherwise the type of a value parameter.
        const TypeSyntax *type() const { return getRequiredNode<TypeSyntax>(0); }
        const SyntaxToken *ellipsis() const { return getOptionalNode<SyntaxToken>(1); }
        // Value parameters only; a type parameter's name is inside its TypeVariableSyntax. Prefer name().
        const SyntaxToken *identifier() const { return getOptionalNode<SyntaxToken>(2); }
        const SyntaxToken *assign() const { return getOptionalNode<SyntaxToken>(3); }
        const TemplateArgumentSyntax *defaultArgument() const { return getOptionalNode<TemplateArgumentSyntax>(4); }

        bool isTypeParameter() const { return type()->kind() == NodeKind::TypeVariableSyntax; }
        bool isPack() const { return ellipsis() != nullptr; }

        const SyntaxToken *name() const {
            return isTypeParameter() ? static_cast<const TypeVariableSyntax *>(type())->identifier() : identifier();
        }
    };

    // '<' templateParam ( ',' templateParam )* '>'
    class TemplateParameterListSyntax final : public SyntaxNode {
    public:
        VELA_SYNTAX_NODE_CTOR(TemplateParameterListSyntax, SyntaxNode);

        const SyntaxToken *lt() const { return getRequiredNode<SyntaxToken>(0); }
        SeparatedSyntaxList<TemplateParameterSyntax> parameters() const {
            return SeparatedSyntaxList<TemplateParameterSyntax>(getOptionalNode<SeparatedListSyntax>(1));
        }
        const SyntaxToken *gt() const { return getRequiredNode<SyntaxToken>(2); }
    };

    // 'where' '(' expression ')'
    class ConstraintClauseSyntax final : public SyntaxNode {
    public:
        VELA_SYNTAX_NODE_CTOR(ConstraintClauseSyntax, SyntaxNode);

        const SyntaxToken *kwWhere() const { return getRequiredNode<SyntaxToken>(0); }
        const SyntaxToken *lparen() const { return getRequiredNode<SyntaxToken>(1); }
        const ExpressionSyntax *condition() const { return getRequiredNode<ExpressionSyntax>(2); }
        const SyntaxToken *rparen() const { return getRequiredNode<SyntaxToken>(3); }
    };

    // "ctor" templateParams? '(' parameters? ')' constraintClause? block
    class ConstructorDeclarationSyntax final : public MemberDeclarationSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(ConstructorDeclarationSyntax, MemberDeclarationSyntax);

        const SyntaxToken *kw() const { return getRequiredNode<SyntaxToken>(0); }
        const TemplateParameterListSyntax *templateParameters() const {
            return getOptionalNode<TemplateParameterListSyntax>(1);
        }
        const SyntaxToken *lparen() const { return getRequiredNode<SyntaxToken>(2); }
        SeparatedSyntaxList<ParameterSyntax> parameters() const {
            return SeparatedSyntaxList<ParameterSyntax>(getOptionalNode<SeparatedListSyntax>(3));
        }
        const SyntaxToken *rparen() const { return getRequiredNode<SyntaxToken>(4); }
        const ConstraintClauseSyntax *constraint() const { return getOptionalNode<ConstraintClauseSyntax>(5); }
        const BlockSyntax *block() const { return getRequiredNode<BlockSyntax>(6); }
    };

    // 'static'? 'fn' returnType funcName templateParams? '(' parameters? ')' constraintClause? block
    class MethodDeclarationSyntax final : public MemberDeclarationSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(MethodDeclarationSyntax, MemberDeclarationSyntax);

        const SyntaxToken *kwStatic() const { return getOptionalNode<SyntaxToken>(0); }
        const SyntaxToken *kwFn() const { return getRequiredNode<SyntaxToken>(1); }
        const TypeSyntax *returnType() const { return getRequiredNode<TypeSyntax>(2); }
        const SyntaxNode *name() const { return getRequiredNode<SyntaxNode>(3); }
        const TemplateParameterListSyntax *templateParameters() const {
            return getOptionalNode<TemplateParameterListSyntax>(4);
        }
        const SyntaxToken *lparen() const { return getRequiredNode<SyntaxToken>(5); }
        SeparatedSyntaxList<ParameterSyntax> parameters() const {
            return SeparatedSyntaxList<ParameterSyntax>(getOptionalNode<SeparatedListSyntax>(6));
        }
        const SyntaxToken *rparen() const { return getRequiredNode<SyntaxToken>(7); }
        const ConstraintClauseSyntax *constraint() const { return getOptionalNode<ConstraintClauseSyntax>(8); }
        const BlockSyntax *block() const { return getRequiredNode<BlockSyntax>(9); }

        bool isStatic() const { return kwStatic() != nullptr; }
    };

    // ('class' | 'struct') IDENTIFIER templateHead? constraintClause? '{' member* '}'
    class TypeDeclarationSyntax : public MemberDeclarationSyntax {
    public:
        const SyntaxToken *kw() const { return getRequiredNode<SyntaxToken>(0); }
        const SyntaxToken *identifier() const { return getRequiredNode<SyntaxToken>(1); }
        const SyntaxNode *templateHead() const { return getOptionalNode<SyntaxNode>(2); }
        const ConstraintClauseSyntax *constraint() const { return getOptionalNode<ConstraintClauseSyntax>(3); }
        const BlockSyntax *block() const { return getRequiredNode<BlockSyntax>(4); }

    protected:
        VELA_SYNTAX_NODE_CTOR(TypeDeclarationSyntax, MemberDeclarationSyntax);
    };

    class ClassDeclarationSyntax final : public TypeDeclarationSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(ClassDeclarationSyntax, TypeDeclarationSyntax);
    };

    class StructDeclarationSyntax final : public TypeDeclarationSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(StructDeclarationSyntax, TypeDeclarationSyntax);
    };

    class UsingDirectiveSyntax final : public MemberDeclarationSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(UsingDirectiveSyntax, MemberDeclarationSyntax);

        const SyntaxToken *kwUsing() const { return getRequiredNode<SyntaxToken>(0); }
        const TypeSyntax *name() const { return getRequiredNode<TypeSyntax>(1); }
        const SyntaxToken *semicolon() const { return getRequiredNode<SyntaxToken>(2); }
    };

    class NamespaceDeclarationSyntax final : public MemberDeclarationSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(NamespaceDeclarationSyntax, MemberDeclarationSyntax);

        const SyntaxToken *kwNamespace() const { return getRequiredNode<SyntaxToken>(0); }
        const TypeSyntax *name() const { return getRequiredNode<TypeSyntax>(1); }
        const BlockSyntax *block() const { return getRequiredNode<BlockSyntax>(2); }
    };

    // type '.' IDENTIFIER — e.g. C.Elem. The right side is an IdentifierNameSyntax or a TemplateNameSyntax.
    class QualifiedNameSyntax final : public TypeSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(QualifiedNameSyntax, TypeSyntax);

        const TypeSyntax *left() const { return getRequiredNode<TypeSyntax>(0); }
        const SyntaxToken *dot() const { return getRequiredNode<SyntaxToken>(1); }
        const TypeSyntax *right() const { return getRequiredNode<TypeSyntax>(2); }
    };

    // type '::' IDENTIFIER templateArgs?
    class NamespaceQualifiedNameSyntax final : public TypeSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(NamespaceQualifiedNameSyntax, TypeSyntax);

        const TypeSyntax *ltype() const { return getRequiredNode<TypeSyntax>(0); }
        const SyntaxToken *coloncolon() const { return getRequiredNode<SyntaxToken>(1); }
        const TypeSyntax *rtype() const { return getRequiredNode<TypeSyntax>(2); }
    };

    // type '[' ( expression | range ) ']' — e.g. Ts[0], Ts[1..]
    class PackIndexTypeSyntax final : public TypeSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(PackIndexTypeSyntax, TypeSyntax);

        const TypeSyntax *pack() const { return getRequiredNode<TypeSyntax>(0); }
        const SyntaxToken *lbracket() const { return getRequiredNode<SyntaxToken>(1); }
        const ExpressionSyntax *index() const { return getRequiredNode<ExpressionSyntax>(2); }
        const SyntaxToken *rbracket() const { return getRequiredNode<SyntaxToken>(3); }
    };

    // expression '.' ( IDENTIFIER templateArgs? ) — the name is an IdentifierNameSyntax or a TemplateNameSyntax
    class MemberAccessExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(MemberAccessExpressionSyntax, ExpressionSyntax);

        const ExpressionSyntax *expression() const { return getRequiredNode<ExpressionSyntax>(0); }
        const SyntaxToken *dot() const { return getRequiredNode<SyntaxToken>(1); }
        const TypeSyntax *name() const { return getRequiredNode<TypeSyntax>(2); }
    };

    // operand '...' — in arguments, template arguments and pack literal elements
    class PackExpansionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(PackExpansionSyntax, ExpressionSyntax);

        const ExpressionSyntax *operand() const { return getRequiredNode<ExpressionSyntax>(0); }
        const SyntaxToken *ellipsis() const { return getRequiredNode<SyntaxToken>(1); }
    };

    // '(' '...' binaryOp unary ')' — e.g. (... + xs)
    class LeftFoldExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(LeftFoldExpressionSyntax, ExpressionSyntax);

        const SyntaxToken *lparen() const { return getRequiredNode<SyntaxToken>(0); }
        const SyntaxToken *ellipsis() const { return getRequiredNode<SyntaxToken>(1); }
        const SyntaxToken *op() const { return getRequiredNode<SyntaxToken>(2); }
        const ExpressionSyntax *operand() const { return getRequiredNode<ExpressionSyntax>(3); }
        const SyntaxToken *rparen() const { return getRequiredNode<SyntaxToken>(4); }
    };

    // '(' unary binaryOp '...' ( binaryOp unary )? ')' — e.g. (xs + ...), (0 + ... + xs)
    // The binary forms share this node; the binder decides the direction from which operand holds the pack.
    class RightFoldExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(RightFoldExpressionSyntax, ExpressionSyntax);

        const SyntaxToken *lparen() const { return getRequiredNode<SyntaxToken>(0); }
        const ExpressionSyntax *operand() const { return getRequiredNode<ExpressionSyntax>(1); }
        const SyntaxToken *op() const { return getRequiredNode<SyntaxToken>(2); }
        const SyntaxToken *ellipsis() const { return getRequiredNode<SyntaxToken>(3); }
        const SyntaxToken *secondOp() const { return getOptionalNode<SyntaxToken>(4); }
        const ExpressionSyntax *secondOperand() const { return getOptionalNode<ExpressionSyntax>(5); }
        const SyntaxToken *rparen() const { return getRequiredNode<SyntaxToken>(6); }

        bool isBinary() const { return secondOp() != nullptr; }
    };

    // '(' ( binaryOp | '!' | '~' ) ')' — e.g. (+)
    class OperatorReferenceExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(OperatorReferenceExpressionSyntax, ExpressionSyntax);

        const SyntaxToken *lparen() const { return getRequiredNode<SyntaxToken>(0); }
        const SyntaxToken *op() const { return getRequiredNode<SyntaxToken>(1); }
        const SyntaxToken *rparen() const { return getRequiredNode<SyntaxToken>(2); }
    };

    // 'operator' overloadableOp
    // closeToken is set for '[]', '[]=' and '()'. assign is set only for '[]='.
    class OperatorNameSyntax final : public SyntaxNode {
    public:
        VELA_SYNTAX_NODE_CTOR(OperatorNameSyntax, SyntaxNode);

        const SyntaxToken *kwOperator() const { return getRequiredNode<SyntaxToken>(0); }
        const SyntaxToken *op() const { return getRequiredNode<SyntaxToken>(1); }
        const SyntaxToken *closeToken() const { return getOptionalNode<SyntaxToken>(2); }
        const SyntaxToken *assign() const { return getOptionalNode<SyntaxToken>(3); }

        bool isIndexSet() const { return assign() != nullptr; }
    };

    // logic_or? '..' logic_or? — only valid inside '[...]' and as a comptime-for source
    class RangeExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(RangeExpressionSyntax, ExpressionSyntax);

        const ExpressionSyntax *lower() const { return getOptionalNode<ExpressionSyntax>(0); }
        const SyntaxToken *dotDot() const { return getRequiredNode<SyntaxToken>(1); }
        const ExpressionSyntax *upper() const { return getOptionalNode<ExpressionSyntax>(2); }
    };

    // '(' ')' | '(' templateArg ',' ( templateArg ( ',' templateArg )* ','? )? ')' — e.g. (int, float)
    class PackLiteralExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(PackLiteralExpressionSyntax, ExpressionSyntax);

        const SyntaxToken *lparen() const { return getRequiredNode<SyntaxToken>(0); }
        SeparatedSyntaxList<TemplateArgumentSyntax> elements() const {
            return SeparatedSyntaxList<TemplateArgumentSyntax>(getOptionalNode<SeparatedListSyntax>(1));
        }
        const SyntaxToken *rparen() const { return getRequiredNode<SyntaxToken>(2); }
    };

    // pattern '=>' expression — the pattern is '_', a type, a concept, a value, or e.g. Vec<$E, $N>
    class ComptimeMatchArmSyntax final : public SyntaxNode {
    public:
        VELA_SYNTAX_NODE_CTOR(ComptimeMatchArmSyntax, SyntaxNode);

        const ExpressionSyntax *pattern() const { return getRequiredNode<ExpressionSyntax>(0); }
        const SyntaxToken *arrow() const { return getRequiredNode<SyntaxToken>(1); }
        const ExpressionSyntax *expression() const { return getRequiredNode<ExpressionSyntax>(2); }
    };

    // 'comptime' 'match' '(' ( type | expression ) ')' '{' matchArm ( ',' matchArm )* ','? '}'
    class ComptimeMatchExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(ComptimeMatchExpressionSyntax, ExpressionSyntax);

        const SyntaxToken *kwComptime() const { return getRequiredNode<SyntaxToken>(0); }
        const SyntaxToken *kwMatch() const { return getRequiredNode<SyntaxToken>(1); }
        const SyntaxToken *lparen() const { return getRequiredNode<SyntaxToken>(2); }
        const ExpressionSyntax *subject() const { return getRequiredNode<ExpressionSyntax>(3); }
        const SyntaxToken *rparen() const { return getRequiredNode<SyntaxToken>(4); }
        const SyntaxToken *lbrace() const { return getRequiredNode<SyntaxToken>(5); }
        SeparatedSyntaxList<ComptimeMatchArmSyntax> arms() const {
            return SeparatedSyntaxList<ComptimeMatchArmSyntax>(getOptionalNode<SeparatedListSyntax>(6));
        }
        const SyntaxToken *rbrace() const { return getRequiredNode<SyntaxToken>(7); }
    };

    // Base of the three requirement forms
    class RequirementSyntax : public SyntaxNode {
    protected:
        VELA_SYNTAX_NODE_CTOR(RequirementSyntax, SyntaxNode);
    };

    // expression ( '->' type )? ';'
    class ExpressionRequirementSyntax final : public RequirementSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(ExpressionRequirementSyntax, RequirementSyntax);

        const ExpressionSyntax *expression() const { return getRequiredNode<ExpressionSyntax>(0); }
        const SyntaxToken *arrow() const { return getOptionalNode<SyntaxToken>(1); }
        const TypeSyntax *resultType() const { return getOptionalNode<TypeSyntax>(2); }
        const SyntaxToken *semicolon() const { return getRequiredNode<SyntaxToken>(3); }
    };

    // '$' scopedName ';'
    class AssociatedTypeRequirementSyntax final : public RequirementSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(AssociatedTypeRequirementSyntax, RequirementSyntax);

        const SyntaxToken *dollar() const { return getRequiredNode<SyntaxToken>(0); }
        const TypeSyntax *name() const { return getRequiredNode<TypeSyntax>(1); }
        const SyntaxToken *semicolon() const { return getRequiredNode<SyntaxToken>(2); }
    };

    // 'fn' returnType scopedName '(' typeList? ')' ';'
    class MethodRequirementSyntax final : public RequirementSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(MethodRequirementSyntax, RequirementSyntax);

        const SyntaxToken *kwFn() const { return getRequiredNode<SyntaxToken>(0); }
        const TypeSyntax *returnType() const { return getRequiredNode<TypeSyntax>(1); }
        const TypeSyntax *name() const { return getRequiredNode<TypeSyntax>(2); }
        const SyntaxToken *lparen() const { return getRequiredNode<SyntaxToken>(3); }
        SeparatedSyntaxList<TypeSyntax> parameterTypes() const {
            return SeparatedSyntaxList<TypeSyntax>(getOptionalNode<SeparatedListSyntax>(4));
        }
        const SyntaxToken *rparen() const { return getRequiredNode<SyntaxToken>(5); }
        const SyntaxToken *semicolon() const { return getRequiredNode<SyntaxToken>(6); }
    };

    // '{' requirement* '}'
    class RequirementBlockSyntax final : public SyntaxNode {
    public:
        VELA_SYNTAX_NODE_CTOR(RequirementBlockSyntax, SyntaxNode);

        const SyntaxToken *lbrace() const { return getRequiredNode<SyntaxToken>(0); }
        SyntaxList<RequirementSyntax> requirements() const {
            return SyntaxList<RequirementSyntax>(getOptionalNode<ListSyntax>(1));
        }
        const SyntaxToken *rbrace() const { return getRequiredNode<SyntaxToken>(2); }
    };

    // 'where' ( '(' parameters? ')' )? requirementBlock
    class WhereExpressionSyntax final : public ExpressionSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(WhereExpressionSyntax, ExpressionSyntax);

        const SyntaxToken *kwWhere() const { return getRequiredNode<SyntaxToken>(0); }
        const SyntaxToken *lparen() const { return getOptionalNode<SyntaxToken>(1); }
        SeparatedSyntaxList<ParameterSyntax> parameters() const {
            return SeparatedSyntaxList<ParameterSyntax>(getOptionalNode<SeparatedListSyntax>(2));
        }
        const SyntaxToken *rparen() const { return getOptionalNode<SyntaxToken>(3); }
        const RequirementBlockSyntax *requirementBlock() const { return getRequiredNode<RequirementBlockSyntax>(4); }
    };

    // 'concept' IDENTIFIER templateParams '=' expression ';'
    class ConceptDeclarationSyntax final : public MemberDeclarationSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(ConceptDeclarationSyntax, MemberDeclarationSyntax);

        const SyntaxToken *kwConcept() const { return getRequiredNode<SyntaxToken>(0); }
        const SyntaxToken *identifier() const { return getRequiredNode<SyntaxToken>(1); }
        const TemplateParameterListSyntax *templateParameters() const { return getRequiredNode<TemplateParameterListSyntax>(2); }
        const SyntaxToken *assign() const { return getRequiredNode<SyntaxToken>(3); }
        const ExpressionSyntax *expression() const { return getRequiredNode<ExpressionSyntax>(4); }
        const SyntaxToken *semicolon() const { return getRequiredNode<SyntaxToken>(5); }
    };

    // 'comptime' ( typeVariable '...'? | type '...'? IDENTIFIER ) '=' expression ';'
    // e.g. comptime $Numeric... = (int, float);   comptime int K = 20;
    class ComptimeVariableDeclarationSyntax final : public MemberDeclarationSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(ComptimeVariableDeclarationSyntax, MemberDeclarationSyntax);

        const SyntaxToken *kwComptime() const { return getRequiredNode<SyntaxToken>(0); }
        // A TypeVariableSyntax when binding a type, otherwise the value's type.
        const TypeSyntax *type() const { return getRequiredNode<TypeSyntax>(1); }
        const SyntaxToken *ellipsis() const { return getOptionalNode<SyntaxToken>(2); }
        // Value binders only; a type binder's name is inside its TypeVariableSyntax. Prefer name().
        const SyntaxToken *identifier() const { return getOptionalNode<SyntaxToken>(3); }
        const SyntaxToken *assign() const { return getRequiredNode<SyntaxToken>(4); }
        const ExpressionSyntax *initializer() const { return getRequiredNode<ExpressionSyntax>(5); }
        const SyntaxToken *semicolon() const { return getRequiredNode<SyntaxToken>(6); }

        bool isTypeBinding() const { return type()->kind() == NodeKind::TypeVariableSyntax; }
        bool isPack() const { return ellipsis() != nullptr; }

        const SyntaxToken *name() const {
            return isTypeBinding() ? static_cast<const TypeVariableSyntax *>(type())->identifier() : identifier();
        }
    };

    // 'comptime' 'if' '(' expression ')' statement ( 'else' statement )?
    class ComptimeIfStatementSyntax final : public StatementSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(ComptimeIfStatementSyntax, StatementSyntax);

        const SyntaxToken *kwComptime() const { return getRequiredNode<SyntaxToken>(0); }
        const SyntaxToken *kwIf() const { return getRequiredNode<SyntaxToken>(1); }
        const SyntaxToken *lparen() const { return getRequiredNode<SyntaxToken>(2); }
        const ExpressionSyntax *condition() const { return getRequiredNode<ExpressionSyntax>(3); }
        const SyntaxToken *rparen() const { return getRequiredNode<SyntaxToken>(4); }
        const StatementSyntax *statementIf() const { return getRequiredNode<StatementSyntax>(5); }
        const SyntaxToken *kwElse() const { return getOptionalNode<SyntaxToken>(6); }
        const StatementSyntax *statementElse() const { return getOptionalNode<StatementSyntax>(7); }
    };

    // 'comptime' 'for' '(' ( typeVariable | type IDENTIFIER ) 'in' ( range | expression ) ')' statement
    // e.g. comptime for ($T in Ts)   comptime for (int i in 0..N)
    class ComptimeForStatementSyntax final : public StatementSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(ComptimeForStatementSyntax, StatementSyntax);

        const SyntaxToken *kwComptime() const { return getRequiredNode<SyntaxToken>(0); }
        const SyntaxToken *kwFor() const { return getRequiredNode<SyntaxToken>(1); }
        const SyntaxToken *lparen() const { return getRequiredNode<SyntaxToken>(2); }
        // A TypeVariableSyntax when iterating types, otherwise the element's type.
        const TypeSyntax *type() const { return getRequiredNode<TypeSyntax>(3); }
        // Value binders only; a type binder's name is inside its TypeVariableSyntax. Prefer name().
        const SyntaxToken *identifier() const { return getOptionalNode<SyntaxToken>(4); }
        const SyntaxToken *kwIn() const { return getRequiredNode<SyntaxToken>(5); }
        // A RangeExpressionSyntax or any expression that yields a pack.
        const ExpressionSyntax *source() const { return getRequiredNode<ExpressionSyntax>(6); }
        const SyntaxToken *rparen() const { return getRequiredNode<SyntaxToken>(7); }
        const StatementSyntax *statement() const { return getRequiredNode<StatementSyntax>(8); }

        bool isTypeBinding() const { return type()->kind() == NodeKind::TypeVariableSyntax; }

        const SyntaxToken *name() const {
            return isTypeBinding() ? static_cast<const TypeVariableSyntax *>(type())->identifier() : identifier();
        }
    };

    // 'comptime' block
    class ComptimeBlockStatementSyntax final : public StatementSyntax {
    public:
        VELA_SYNTAX_NODE_CTOR(ComptimeBlockStatementSyntax, StatementSyntax);

        const SyntaxToken *kwComptime() const { return getRequiredNode<SyntaxToken>(0); }
        const BlockSyntax *block() const { return getRequiredNode<BlockSyntax>(1); }
    };

    class CompilationUnitSyntax final : public SyntaxNode {
    public:
        VELA_SYNTAX_NODE_CTOR(CompilationUnitSyntax, SyntaxNode);

        SyntaxList<UsingDirectiveSyntax> usingDirectives() const {
            return SyntaxList<UsingDirectiveSyntax>(getOptionalNode<ListSyntax>(0));
        }
        SyntaxList<MemberDeclarationSyntax> memberDeclarations() const {
            return SyntaxList<MemberDeclarationSyntax>(getOptionalNode<ListSyntax>(1));
        }
        const SyntaxToken *eof() const { return getRequiredNode<SyntaxToken>(2); }
    };

    class UndefinedSyntax final : public SyntaxNode {
    public:
        VELA_SYNTAX_NODE_CTOR(UndefinedSyntax, SyntaxNode);
    };
} // namespace vela::parse

#undef VELA_SYNTAX_NODE_CTOR

#endif //VELA_SYNTAX_NODE_CONCRETE_H