#ifndef VELA_GREEN_NONTERMINALS_H
#define VELA_GREEN_NONTERMINALS_H

#include <vector>

#include "green_node_fwds.h"
#include "frontend/diagnostic.h"

#define VELA_GREEN_NODE_CTOR_AND_FRIENDS(Name, N)                     \
	Name(std::array<GreenRef<const GreenNode>, N> &&slots,            \
	     std::vector<Diagnostic *> &&diagnostics)                     \
	     : GreenNodeN(std::move(slots), std::move(diagnostics)) { }   \
                                                                      \
	friend struct ::vela::parse::GreenCreationAccess;

namespace vela::parse {
	class GreenCompilationUnitSyntax final : public GreenNodeN<GreenCompilationUnitSyntax, 3> {
	public:
		static GreenRef<const GreenCompilationUnitSyntax> create(GreenRef<const GreenNode> usingDirectives,
		                                                         GreenRef<const GreenNode> memberDeclarations,
		                                                         GreenRef<const GreenToken> eof,
		                                                         std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenCompilationUnitSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(usingDirectives), std::move(memberDeclarations), std::move(eof) },
				std::move(diagnostics)
			);
		}

		const GreenNode *usingDirectives() const { return slot(0); }
		const GreenNode *memberDeclarations() const { return slot(1); }
		const GreenToken *eof() const { return static_cast<const GreenToken *>(slot(2)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenCompilationUnitSyntax, 3)
	};

	class GreenUsingDirectiveSyntax final : public GreenNodeN<GreenUsingDirectiveSyntax, 3> {
	public:
		static GreenRef<const GreenUsingDirectiveSyntax> create(GreenRef<const GreenToken> kw,
		                                                        GreenRef<const GreenNode> name,
		                                                        GreenRef<const GreenToken> semicolon,
		                                                        std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenUsingDirectiveSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(kw), std::move(name), std::move(semicolon) },
				std::move(diagnostics)
			);
		}

		const GreenToken *kw() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenNode *name() const { return slot(1); }
		const GreenToken *semicolon() const { return static_cast<const GreenToken *>(slot(2)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenUsingDirectiveSyntax, 3)
	};

	class GreenNamespaceDeclarationSyntax final : public GreenNodeN<GreenNamespaceDeclarationSyntax, 3> {
	public:
		static GreenRef<const GreenNamespaceDeclarationSyntax> create(GreenRef<const GreenToken> kw,
		                                                              GreenRef<const GreenNode> name,
		                                                              GreenRef<const GreenNode> block,
		                                                              std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenNamespaceDeclarationSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(kw), std::move(name), std::move(block) },
				std::move(diagnostics)
			);
		}

		const GreenToken *kw() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenNode *name() const { return slot(1); }
		const GreenNode *block() const { return slot(2); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenNamespaceDeclarationSyntax, 3)
	};

	// ('class' | 'struct') IDENTIFIER templateHead? constraintClause? '{' member* '}'
	class GreenClassDeclarationSyntax final : public GreenNodeN<GreenClassDeclarationSyntax, 5> {
	public:
		static GreenRef<const GreenClassDeclarationSyntax> create(GreenRef<const GreenToken> kw,
		                                                          GreenRef<const GreenToken> identifier,
		                                                          GreenRef<const GreenNode> templateHead,
		                                                          GreenRef<const GreenNode> constraint,
		                                                          GreenRef<const GreenNode> block,
		                                                          std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenClassDeclarationSyntax>(
				std::array<GreenRef<const GreenNode>, 5>{
					std::move(kw), std::move(identifier), std::move(templateHead), std::move(constraint), std::move(block)
				},
				std::move(diagnostics)
			);
		}

		const GreenToken *kw() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenToken *identifier() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenNode *templateHead() const { return slot(2); }
		const GreenNode *constraint() const { return slot(3); }
		const GreenNode *block() const { return slot(4); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenClassDeclarationSyntax, 5)
	};

	// ('class' | 'struct') IDENTIFIER templateHead? constraintClause? '{' member* '}'
	class GreenStructDeclarationSyntax final : public GreenNodeN<GreenStructDeclarationSyntax, 5> {
	public:
		static GreenRef<const GreenStructDeclarationSyntax> create(GreenRef<const GreenToken> kw,
		                                                           GreenRef<const GreenToken> identifier,
		                                                           GreenRef<const GreenNode> templateHead,
		                                                           GreenRef<const GreenNode> constraint,
		                                                           GreenRef<const GreenNode> block,
		                                                           std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenStructDeclarationSyntax>(
				std::array<GreenRef<const GreenNode>, 5>{
					std::move(kw), std::move(identifier), std::move(templateHead), std::move(constraint), std::move(block)
				},
				std::move(diagnostics)
			);
		}

		const GreenToken *kw() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenToken *identifier() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenNode *templateHead() const { return slot(2); }
		const GreenNode *constraint() const { return slot(3); }
		const GreenNode *block() const { return slot(4); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenStructDeclarationSyntax, 5)
	};

    // "ctor" templateParams? '(' parameters? ')' constraintClause? block
    class GreenConstructorDeclarationSyntax final : public GreenNodeN<GreenConstructorDeclarationSyntax, 7> {
    public:
        static GreenRef<const GreenConstructorDeclarationSyntax> create(GreenRef<const GreenToken> kw,
                                                                        GreenRef<const GreenNode> templateParams,
                                                                        GreenRef<const GreenToken> lparen,
                                                                        GreenRef<const GreenNodeList> parameters,
                                                                        GreenRef<const GreenToken> rparen,
                                                                        GreenRef<const GreenNode> constraint,
                                                                        GreenRef<const GreenNode> block,
                                                                        std::vector<Diagnostic *> diagnostics = {}) {
            return GreenCreationAccess::make<GreenConstructorDeclarationSyntax>(
                std::array<GreenRef<const GreenNode>, 7>{
                    std::move(kw), std::move(templateParams), std::move(lparen), std::move(parameters),
                    std::move(rparen), std::move(constraint), std::move(block)
                },
                std::move(diagnostics)
            );
        }

        const GreenToken *kw() const { return static_cast<const GreenToken *>(slot(0)); }
        const GreenNode *templateParams() const { return slot(1); }
        const GreenToken *lparen() const { return static_cast<const GreenToken *>(slot(2)); }
        const GreenNodeList *parameters() const { return static_cast<const GreenNodeList *>(slot(3)); }
        const GreenToken *rparen() const { return static_cast<const GreenToken *>(slot(4)); }
        const GreenNode *constraints() const { return slot(5); }
        const GreenNode *block() const { return slot(6); }

    private:
        VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenConstructorDeclarationSyntax, 7)
    };

    // type IDENTIFIER ';'
    // 'static' type IDENTIFIER ( '=' expression )? ';'
	class GreenFieldDeclarationSyntax final : public GreenNodeN<GreenFieldDeclarationSyntax, 3> {
	public:
		static GreenRef<const GreenFieldDeclarationSyntax> create(GreenRef<const GreenToken> kwStatic,
		                                                          GreenRef<const GreenNode> declaration,
		                                                          GreenRef<const GreenToken> semicolon,
		                                                          std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenFieldDeclarationSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(kwStatic), std::move(declaration), std::move(semicolon) },
				std::move(diagnostics)
			);
		}

	    const GreenToken *kwStatic() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenNode *declaration() const { return slot(1); }
		const GreenToken *semicolon() const { return static_cast<const GreenToken *>(slot(2)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenFieldDeclarationSyntax, 3)
	};

	// 'static'? 'fn' returnType funcName templateParams? '(' parameters? ')' constraintClause? block
	class GreenMethodDeclarationSyntax final : public GreenNodeN<GreenMethodDeclarationSyntax, 10> {
	public:
		static GreenRef<const GreenMethodDeclarationSyntax> create(GreenRef<const GreenToken> kwStatic,
		                                                           GreenRef<const GreenToken> kwFn,
		                                                           GreenRef<const GreenNode> ret,
		                                                           GreenRef<const GreenNode> name,
		                                                           GreenRef<const GreenNode> templateParams,
		                                                           GreenRef<const GreenToken> lparen,
		                                                           GreenRef<const GreenNodeList> parameters,
		                                                           GreenRef<const GreenToken> rparen,
		                                                           GreenRef<const GreenNode> constraint,
		                                                           GreenRef<const GreenNode> block,
		                                                           std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenMethodDeclarationSyntax>(
				std::array<GreenRef<const GreenNode>, 10>{
					std::move(kwStatic), std::move(kwFn), std::move(ret), std::move(name), std::move(templateParams),
                    std::move(lparen), std::move(parameters), std::move(rparen), std::move(constraint), std::move(block)
				},
				std::move(diagnostics)
			);
		}

	    const GreenToken *kwStatic() const { return static_cast<const GreenToken *>(slot(0)); }
	    const GreenToken *kwFn() const { return static_cast<const GreenToken *>(slot(1)); }
	    const GreenNode *ret() const { return slot(2); }
	    const GreenNode *name() const { return slot(3); }
	    const GreenNode *templateParams() const { return slot(4); }
	    const GreenToken *lparen() const { return static_cast<const GreenToken *>(slot(5)); }
	    const GreenNodeList *parameters() const { return static_cast<const GreenNodeList *>(slot(6)); }
	    const GreenToken *rparen() const { return static_cast<const GreenToken *>(slot(7)); }
	    const GreenNode *constraints() const { return slot(8); }
	    const GreenNode *block() const { return slot(9); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenMethodDeclarationSyntax, 10)
	};

    // type "..."? IDENTIFIER ;
	class GreenParameterSyntax final : public GreenNodeN<GreenParameterSyntax, 3> {
	public:
		static GreenRef<const GreenParameterSyntax> create(GreenRef<const GreenNode> type,
		                                                   GreenRef<const GreenToken> ellipsis,
		                                                   GreenRef<const GreenToken> identifier,
		                                                   std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenParameterSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(type), std::move(ellipsis), std::move(identifier) },
				std::move(diagnostics)
			);
		}

		const GreenNode *type() const { return slot(0); }
	    const GreenToken *ellipsis() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenToken *identifier() const { return static_cast<const GreenToken *>(slot(2)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenParameterSyntax, 3)
	};

	class GreenVariableDeclarationSyntax final : public GreenNodeN<GreenVariableDeclarationSyntax, 5> {
	public:
		static GreenRef<const GreenVariableDeclarationSyntax> create(GreenRef<const GreenNode> type,
		                                                             GreenRef<const GreenToken> ellipsis,
		                                                             GreenRef<const GreenToken> identifier,
		                                                             GreenRef<const GreenToken> assign,
		                                                             GreenRef<const GreenNode> initializer,
		                                                             std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenVariableDeclarationSyntax>(
				std::array<GreenRef<const GreenNode>, 5>{
				    std::move(type), std::move(ellipsis), std::move(identifier),
				    std::move(assign), std::move(initializer)
				},
				std::move(diagnostics)
			);
		}

		const GreenNode *type() const { return slot(0); }
	    const GreenToken *ellipsis() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenToken *identifier() const { return static_cast<const GreenToken *>(slot(2)); }
		const GreenToken *assign() const { return static_cast<const GreenToken *>(slot(3)); }
		const GreenNode *initializer() const { return slot(4); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenVariableDeclarationSyntax, 5)
	};

	class GreenPredefinedTypeSyntax final : public GreenNodeN<GreenPredefinedTypeSyntax, 1> {
	public:
		static GreenRef<const GreenPredefinedTypeSyntax> create(GreenRef<const GreenToken> type,
		                                                        std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenPredefinedTypeSyntax>(
				std::array<GreenRef<const GreenNode>, 1>{ std::move(type) },
				std::move(diagnostics)
			);
		}

		const GreenToken *type() const { return static_cast<const GreenToken *>(slot(0)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenPredefinedTypeSyntax, 1)
	};

	class GreenIdentifierNameSyntax final : public GreenNodeN<GreenIdentifierNameSyntax, 1> {
	public:
		static GreenRef<const GreenIdentifierNameSyntax> create(GreenRef<const GreenToken> identifier,
		                                                        std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenIdentifierNameSyntax>(
				std::array<GreenRef<const GreenNode>, 1>{ std::move(identifier) },
				std::move(diagnostics)
			);
		}

		const GreenToken *identifier() const { return static_cast<const GreenToken *>(slot(0)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenIdentifierNameSyntax, 1)
	};

	class GreenNamespaceQualifiedNameSyntax final : public GreenNodeN<GreenNamespaceQualifiedNameSyntax, 3> {
	public:
		static GreenRef<const GreenNamespaceQualifiedNameSyntax> create(GreenRef<const GreenNode> ltype,
		                                                                GreenRef<const GreenToken> coloncolon,
		                                                                GreenRef<const GreenNode> rtype,
		                                                                std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenNamespaceQualifiedNameSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(ltype), std::move(coloncolon), std::move(rtype) },
				std::move(diagnostics)
			);
		}

		const GreenNode *ltype() const { return slot(0); }
		const GreenToken *coloncolon() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenNode *rtype() const { return slot(2); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenNamespaceQualifiedNameSyntax, 3)
	};

	class GreenArrayTypeSyntax final : public GreenNodeN<GreenArrayTypeSyntax, 3> {
	public:
		static GreenRef<const GreenArrayTypeSyntax> create(GreenRef<const GreenNode> type,
		                                                   GreenRef<const GreenToken> lbracket,
		                                                   GreenRef<const GreenToken> rbracket,
		                                                   std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenArrayTypeSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(type), std::move(lbracket), std::move(rbracket) },
				std::move(diagnostics)
			);
		}

		const GreenNode *elementType() const { return slot(0); }
		const GreenToken *lbracket() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenToken *rbracket() const { return static_cast<const GreenToken *>(slot(2)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenArrayTypeSyntax, 3)
	};

    // '{' ( varDecl | comptimeVarDecl | statement )* '}'
    class GreenBlockSyntax final : public GreenNodeN<GreenBlockSyntax, 3> {
    public:
        static GreenRef<const GreenBlockSyntax> create(GreenRef<const GreenToken> lbrace,
                                                       GreenRef<const GreenNodeList> statements,
                                                       GreenRef<const GreenToken> rbrace,
                                                       std::vector<Diagnostic *> diagnostics = {}) {
            return GreenCreationAccess::make<GreenBlockSyntax>(
                std::array<GreenRef<const GreenNode>, 3>{ std::move(lbrace), std::move(statements), std::move(rbrace) },
                std::move(diagnostics)
            );
        }

        const GreenToken *lbrace() const { return static_cast<const GreenToken *>(slot(0)); }
        const GreenNodeList *statements() const { return static_cast<const GreenNodeList *>(slot(1)); }
        const GreenToken *rbrace() const { return static_cast<const GreenToken *>(slot(2)); }

    private:
        VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenBlockSyntax, 3)
    };

	class GreenLocalDeclarationStatementSyntax final : public GreenNodeN<GreenLocalDeclarationStatementSyntax, 2> {
	public:
		static GreenRef<const GreenLocalDeclarationStatementSyntax> create(GreenRef<const GreenNode> declaration,
		                                                                   GreenRef<const GreenToken> semicolon,
		                                                                   std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenLocalDeclarationStatementSyntax>(
				std::array<GreenRef<const GreenNode>, 2>{ std::move(declaration), std::move(semicolon) },
				std::move(diagnostics)
			);
		}

		const GreenNode *declaration() const { return slot(0); }
		const GreenToken *semicolon() const { return static_cast<const GreenToken *>(slot(1)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenLocalDeclarationStatementSyntax, 2)
	};

	class GreenExpressionStatementSyntax final : public GreenNodeN<GreenExpressionStatementSyntax, 2> {
	public:
		static GreenRef<const GreenExpressionStatementSyntax> create(GreenRef<const GreenNode> expression,
		                                                             GreenRef<const GreenToken> semicolon,
		                                                             std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenExpressionStatementSyntax>(
				std::array<GreenRef<const GreenNode>, 2>{ std::move(expression), std::move(semicolon) },
				std::move(diagnostics)
			);
		}

		const GreenNode *expression() const { return slot(0); }
		const GreenToken *semicolon() const { return static_cast<const GreenToken *>(slot(1)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenExpressionStatementSyntax, 2)
	};

	class GreenIfStatementSyntax final : public GreenNodeN<GreenIfStatementSyntax, 7> {
	public:
		static GreenRef<const GreenIfStatementSyntax> create(GreenRef<const GreenToken> kwIf,
		                                                     GreenRef<const GreenToken> lparen,
		                                                     GreenRef<const GreenNode> condition,
		                                                     GreenRef<const GreenToken> rparen,
		                                                     GreenRef<const GreenNode> statement,
		                                                     GreenRef<const GreenToken> kwElse,
		                                                     GreenRef<const GreenNode> elseStatement,
		                                                     std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenIfStatementSyntax>(
				std::array<GreenRef<const GreenNode>, 7>{
					std::move(kwIf), std::move(lparen), std::move(condition), std::move(rparen), std::move(statement), std::move(kwElse),
					std::move(elseStatement)
				},
				std::move(diagnostics)
			);
		}

		const GreenToken *kwIf() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenToken *lparen() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenNode *condition() const { return slot(2); }
		const GreenToken *rparen() const { return static_cast<const GreenToken *>(slot(3)); }
		const GreenNode *statement() const { return slot(4); }
		const GreenToken *kwElse() const { return static_cast<const GreenToken *>(slot(5)); }
		const GreenNode *elseStatement() const { return slot(6); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenIfStatementSyntax, 7)
	};

	class GreenConditionalExpressionSyntax final : public GreenNodeN<GreenConditionalExpressionSyntax, 5> {
	public:
		static GreenRef<const GreenConditionalExpressionSyntax> create(GreenRef<const GreenNode> condition,
		                                                               GreenRef<const GreenToken> qmark,
		                                                               GreenRef<const GreenNode> whenTrue,
		                                                               GreenRef<const GreenToken> colon,
		                                                               GreenRef<const GreenNode> whenFalse,
		                                                               std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenConditionalExpressionSyntax>(
				std::array<GreenRef<const GreenNode>, 5>{ std::move(condition), std::move(qmark), std::move(whenTrue), std::move(colon), std::move(whenFalse) },
				std::move(diagnostics)
			);
		}

		const GreenNode *condition() const { return slot(0); }
		const GreenToken *qmark() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenNode *whenTrue() const { return slot(2); }
		const GreenToken *colon() const { return static_cast<const GreenToken *>(slot(3)); }
		const GreenNode *whenFalse() const { return slot(4); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenConditionalExpressionSyntax, 5)
	};

	class GreenWhileStatementSyntax final : public GreenNodeN<GreenWhileStatementSyntax, 5> {
	public:
		static GreenRef<const GreenWhileStatementSyntax> create(GreenRef<const GreenToken> kw,
		                                                        GreenRef<const GreenToken> lparen,
		                                                        GreenRef<const GreenNode> condition,
		                                                        GreenRef<const GreenToken> rparen,
		                                                        GreenRef<const GreenNode> statement,
		                                                        std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenWhileStatementSyntax>(
				std::array<GreenRef<const GreenNode>, 5>{ std::move(kw), std::move(lparen), std::move(condition), std::move(rparen), std::move(statement) },
				std::move(diagnostics)
			);
		}

		const GreenToken *kw() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenToken *lparen() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenNode *condition() const { return slot(2); }
		const GreenToken *rparen() const { return static_cast<const GreenToken *>(slot(3)); }
		const GreenNode *statement() const { return slot(4); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenWhileStatementSyntax, 5)
	};

	class GreenForStatementSyntax final : public GreenNodeN<GreenForStatementSyntax, 10> {
	public:
		static GreenRef<const GreenForStatementSyntax> create(GreenRef<const GreenToken> kw,
		                                                      GreenRef<const GreenToken> lparen,
		                                                      GreenRef<const GreenNode> initializer,
		                                                      GreenRef<const GreenNodeList> initializers,
		                                                      GreenRef<const GreenToken> semi1,
		                                                      GreenRef<const GreenNode> condition,
		                                                      GreenRef<const GreenToken> semi2,
		                                                      GreenRef<const GreenNodeList> incrementors,
		                                                      GreenRef<const GreenToken> rparen,
		                                                      GreenRef<const GreenNode> statement,
		                                                      std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenForStatementSyntax>(
				std::array<GreenRef<const GreenNode>, 10>{
					std::move(kw), std::move(lparen), std::move(initializer), std::move(initializers), std::move(semi1), std::move(condition), std::move(semi2),
					std::move(incrementors), std::move(rparen), std::move(statement)
				},
				std::move(diagnostics)
			);
		}

		const GreenToken *kw() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenToken *lparen() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenNode *initializer() const { return slot(2); }
		const GreenNodeList *initializers() const { return static_cast<const GreenNodeList *>(slot(3)); }
		const GreenToken *semi1() const { return static_cast<const GreenToken *>(slot(4)); }
		const GreenNode *condition() const { return slot(5); }
		const GreenToken *semi2() const { return static_cast<const GreenToken *>(slot(6)); }
		const GreenNodeList *incrementors() const { return static_cast<const GreenNodeList *>(slot(7)); }
		const GreenToken *rparen() const { return static_cast<const GreenToken *>(slot(8)); }
		const GreenNode *statement() const { return slot(9); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenForStatementSyntax, 10)
	};

	class GreenReturnStatementSyntax final : public GreenNodeN<GreenReturnStatementSyntax, 3> {
	public:
		static GreenRef<const GreenReturnStatementSyntax> create(GreenRef<const GreenToken> kw,
		                                                         GreenRef<const GreenNode> expression,
		                                                         GreenRef<const GreenToken> semicolon,
		                                                         std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenReturnStatementSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(kw), std::move(expression), std::move(semicolon) },
				std::move(diagnostics)
			);
		}

		const GreenToken *kw() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenNode *expression() const { return slot(1); }
		const GreenToken *semicolon() const { return static_cast<const GreenToken *>(slot(2)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenReturnStatementSyntax, 3)
	};

	class GreenLiteralExpressionSyntax final : public GreenNodeN<GreenLiteralExpressionSyntax, 1> {
	public:
		static GreenRef<const GreenLiteralExpressionSyntax> create(GreenRef<const GreenToken> literal,
		                                                           std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenLiteralExpressionSyntax>(
				std::array<GreenRef<const GreenNode>, 1>{ std::move(literal) },
				std::move(diagnostics)
			);
		}

		const GreenToken *literal() const { return static_cast<const GreenToken *>(slot(0)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenLiteralExpressionSyntax, 1)
	};

	class GreenThisExpressionSyntax final : public GreenNodeN<GreenThisExpressionSyntax, 1> {
	public:
		static GreenRef<const GreenThisExpressionSyntax> create(GreenRef<const GreenToken> kw,
		                                                        std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenThisExpressionSyntax>(
				std::array<GreenRef<const GreenNode>, 1>{ std::move(kw) },
				std::move(diagnostics)
			);
		}

		const GreenToken *kw() const { return static_cast<const GreenToken *>(slot(0)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenThisExpressionSyntax, 1)
	};

	class GreenPrefixUnaryExpressionSyntax final : public GreenNodeN<GreenPrefixUnaryExpressionSyntax, 2> {
	public:
		static GreenRef<const GreenPrefixUnaryExpressionSyntax> create(GreenRef<const GreenToken> op,
		                                                               GreenRef<const GreenNode> operand,
		                                                               std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenPrefixUnaryExpressionSyntax>(
				std::array<GreenRef<const GreenNode>, 2>{ std::move(op), std::move(operand) },
				std::move(diagnostics)
			);
		}

		const GreenToken *op() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenNode *operand() const { return slot(1); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenPrefixUnaryExpressionSyntax, 2)
	};

	class GreenPostfixUnaryExpressionSyntax final : public GreenNodeN<GreenPostfixUnaryExpressionSyntax, 2> {
	public:
		static GreenRef<const GreenPostfixUnaryExpressionSyntax> create(GreenRef<const GreenToken> op,
		                                                                GreenRef<const GreenNode> operand,
		                                                                std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenPostfixUnaryExpressionSyntax>(
				std::array<GreenRef<const GreenNode>, 2>{ std::move(op), std::move(operand) },
				std::move(diagnostics)
			);
		}

		const GreenToken *op() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenNode *operand() const { return slot(1); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenPostfixUnaryExpressionSyntax, 2)
	};

	class GreenBinaryExpressionSyntax final : public GreenNodeN<GreenBinaryExpressionSyntax, 3> {
	public:
		static GreenRef<const GreenBinaryExpressionSyntax> create(GreenRef<const GreenNode> lhs,
		                                                          GreenRef<const GreenToken> op,
		                                                          GreenRef<const GreenNode> rhs,
		                                                          std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenBinaryExpressionSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(lhs), std::move(op), std::move(rhs) },
				std::move(diagnostics)
			);
		}

		const GreenNode *lhs() const { return slot(0); }
		const GreenToken *op() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenNode *rhs() const { return slot(2); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenBinaryExpressionSyntax, 3)
	};

	class GreenAssignmentExpressionSyntax final : public GreenNodeN<GreenAssignmentExpressionSyntax, 3> {
	public:
		static GreenRef<const GreenAssignmentExpressionSyntax> create(GreenRef<const GreenNode> lhs,
		                                                              GreenRef<const GreenToken> assignment,
		                                                              GreenRef<const GreenNode> rhs,
		                                                              std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenAssignmentExpressionSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(lhs), std::move(assignment), std::move(rhs) },
				std::move(diagnostics)
			);
		}

		const GreenNode *lhs() const { return slot(0); }
		const GreenToken *assignment() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenNode *rhs() const { return slot(2); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenAssignmentExpressionSyntax, 3)
	};

	class GreenInvocationExpressionSyntax final : public GreenNodeN<GreenInvocationExpressionSyntax, 4> {
	public:
		static GreenRef<const GreenInvocationExpressionSyntax> create(GreenRef<const GreenNode> expression,
		                                                              GreenRef<const GreenToken> lparen,
		                                                              GreenRef<const GreenNodeList> arguments,
		                                                              GreenRef<const GreenToken> rparen,
		                                                              std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenInvocationExpressionSyntax>(
				std::array<GreenRef<const GreenNode>, 4>{ std::move(expression), std::move(lparen), std::move(arguments), std::move(rparen) },
				std::move(diagnostics)
			);
		}

		const GreenNode *expression() const { return slot(0); }
		const GreenToken *lparen() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenNodeList *arguments() const { return static_cast<const GreenNodeList *>(slot(2)); }
		const GreenToken *rparen() const { return static_cast<const GreenToken *>(slot(3)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenInvocationExpressionSyntax, 4)
	};

	class GreenElementAccessExpressionSyntax final : public GreenNodeN<GreenElementAccessExpressionSyntax, 4> {
	public:
		static GreenRef<const GreenElementAccessExpressionSyntax> create(GreenRef<const GreenNode> expression,
		                                                                 GreenRef<const GreenToken> lbracket,
		                                                                 GreenRef<const GreenNode> index,
		                                                                 GreenRef<const GreenToken> rbracket,
		                                                                 std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenElementAccessExpressionSyntax>(
				std::array<GreenRef<const GreenNode>, 4>{ std::move(expression), std::move(lbracket), std::move(index), std::move(rbracket) },
				std::move(diagnostics)
			);
		}

		const GreenNode *expression() const { return slot(0); }
		const GreenToken *lbracket() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenNode *index() const { return slot(2); }
		const GreenToken *rbracket() const { return static_cast<const GreenToken *>(slot(3)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenElementAccessExpressionSyntax, 4)
	};

    // scopedName initializer
    // 'new' scopedName initializer
    // 'new' scopedName '(' arguments? ')' initializer?
    class GreenObjectCreationExpressionSyntax final : public GreenNodeN<GreenObjectCreationExpressionSyntax, 6> {
    public:
        static GreenRef<const GreenObjectCreationExpressionSyntax> create(GreenRef<const GreenToken> kw,
                                                                          GreenRef<const GreenNode> type,
                                                                          GreenRef<const GreenToken> lparen,
                                                                          GreenRef<const GreenNodeList> arguments,
                                                                          GreenRef<const GreenToken> rparen,
                                                                          GreenRef<const GreenNode> initializer,
                                                                          std::vector<Diagnostic *> diagnostics = {}) {
            return GreenCreationAccess::make<GreenObjectCreationExpressionSyntax>(
                std::array<GreenRef<const GreenNode>, 6>{
                    std::move(kw), std::move(type), std::move(lparen), std::move(arguments), std::move(rparen), std::move(initializer)
                },
                std::move(diagnostics)
            );
        }

        const GreenToken *kw() const { return static_cast<const GreenToken *>(slot(0)); }
        const GreenNode *type() const { return slot(1); }
        const GreenToken *lparen() const { return static_cast<const GreenToken *>(slot(2)); }
        const GreenNodeList *arguments() const { return static_cast<const GreenNodeList *>(slot(3)); }
        const GreenToken *rparen() const { return static_cast<const GreenToken *>(slot(4)); }
        const GreenNode *initializer() const { return slot(5); }

    private:
        VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenObjectCreationExpressionSyntax, 6)
    };

	class GreenInitializerExpressionSyntax final : public GreenNodeN<GreenInitializerExpressionSyntax, 3> {
	public:
		static GreenRef<const GreenInitializerExpressionSyntax> create(GreenRef<const GreenToken> lbrace,
		                                                               GreenRef<const GreenNodeList> expressions,
		                                                               GreenRef<const GreenToken> rbrace,
		                                                               std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenInitializerExpressionSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(lbrace), std::move(expressions), std::move(rbrace) },
				std::move(diagnostics)
			);
		}

		const GreenToken *lbrace() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenNodeList *expressions() const { return static_cast<const GreenNodeList *>(slot(1)); }
		const GreenToken *rbrace() const { return static_cast<const GreenToken *>(slot(2)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenInitializerExpressionSyntax, 3)
	};

	class GreenArrayCreationExpressionSyntax final : public GreenNodeN<GreenArrayCreationExpressionSyntax, 6> {
	public:
		static GreenRef<const GreenArrayCreationExpressionSyntax> create(GreenRef<const GreenToken> kw,
		                                                                 GreenRef<const GreenNode> type,
		                                                                 GreenRef<const GreenToken> lbracket,
		                                                                 GreenRef<const GreenNode> size,
		                                                                 GreenRef<const GreenToken> rbracket,
		                                                                 GreenRef<const GreenNode> initializer,
		                                                                 std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenArrayCreationExpressionSyntax>(
				std::array<GreenRef<const GreenNode>, 6>{
					std::move(kw), std::move(type), std::move(lbracket), std::move(size), std::move(rbracket), std::move(initializer)
				},
				std::move(diagnostics)
			);
		}

		const GreenToken *kw() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenNode *type() const { return slot(1); }
		const GreenToken *lbracket() const { return static_cast<const GreenToken *>(slot(2)); }
		const GreenNode *size() const { return slot(3); }
		const GreenToken *rbracket() const { return static_cast<const GreenToken *>(slot(4)); }
		const GreenNode *initializer() const { return slot(5); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenArrayCreationExpressionSyntax, 6)
	};

	// '<' templateParam ( ',' templateParam )* '>'
	class GreenTemplateParameterListSyntax final : public GreenNodeN<GreenTemplateParameterListSyntax, 3> {
	public:
		static GreenRef<const GreenTemplateParameterListSyntax> create(GreenRef<const GreenToken> lt,
		                                                               GreenRef<const GreenNodeList> parameters,
		                                                               GreenRef<const GreenToken> gt,
		                                                               std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenTemplateParameterListSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(lt), std::move(parameters), std::move(gt) },
				std::move(diagnostics)
			);
		}

		const GreenToken *lt() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenNodeList *parameters() const { return static_cast<const GreenNodeList *>(slot(1)); }
		const GreenToken *gt() const { return static_cast<const GreenToken *>(slot(2)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenTemplateParameterListSyntax, 3)
	};

	// typeVariable '...'? ( '=' templateArg )?       — $T, Number $T, $Ts..., $F<$>
	// type '...'? IDENTIFIER ( '=' templateArg )?    — int N, int... Ns
	class GreenTemplateParameterSyntax final : public GreenNodeN<GreenTemplateParameterSyntax, 5> {
	public:
		static GreenRef<const GreenTemplateParameterSyntax> create(GreenRef<const GreenNode> type,
		                                                           GreenRef<const GreenToken> ellipsis,
		                                                           GreenRef<const GreenToken> identifier,
		                                                           GreenRef<const GreenToken> assign,
		                                                           GreenRef<const GreenNode> defaultArgument,
		                                                           std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenTemplateParameterSyntax>(
				std::array<GreenRef<const GreenNode>, 5>{
					std::move(type), std::move(ellipsis), std::move(identifier), std::move(assign), std::move(defaultArgument)
				},
				std::move(diagnostics)
			);
		}

		const GreenNode *type() const { return slot(0); }
		const GreenToken *ellipsis() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenToken *identifier() const { return static_cast<const GreenToken *>(slot(2)); }
		const GreenToken *assign() const { return static_cast<const GreenToken *>(slot(3)); }
		const GreenNode *defaultArgument() const { return slot(4); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenTemplateParameterSyntax, 5)
	};

	// '<' templateArg ( ',' templateArg )* '>'
	class GreenTemplateArgumentListSyntax final : public GreenNodeN<GreenTemplateArgumentListSyntax, 3> {
	public:
		static GreenRef<const GreenTemplateArgumentListSyntax> create(GreenRef<const GreenToken> lt,
		                                                              GreenRef<const GreenNodeList> arguments,
		                                                              GreenRef<const GreenToken> gt,
		                                                              std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenTemplateArgumentListSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(lt), std::move(arguments), std::move(gt) },
				std::move(diagnostics)
			);
		}

		const GreenToken *lt() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenNodeList *arguments() const { return static_cast<const GreenNodeList *>(slot(1)); }
		const GreenToken *gt() const { return static_cast<const GreenToken *>(slot(2)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenTemplateArgumentListSyntax, 3)
	};

	// ( type | bitwise_or ) — represented via PackExpansionSyntax
	class GreenTemplateArgumentSyntax final : public GreenNodeN<GreenTemplateArgumentSyntax, 1> {
	public:
		static GreenRef<const GreenTemplateArgumentSyntax> create(GreenRef<const GreenNode> value,
		                                                          std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenTemplateArgumentSyntax>(
				std::array<GreenRef<const GreenNode>, 1>{ std::move(value) },
				std::move(diagnostics)
			);
		}

		const GreenNode *value() const { return slot(0); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenTemplateArgumentSyntax, 1)
	};

	// IDENTIFIER templateArgs
	class GreenTemplateNameSyntax final : public GreenNodeN<GreenTemplateNameSyntax, 2> {
	public:
		static GreenRef<const GreenTemplateNameSyntax> create(GreenRef<const GreenToken> identifier,
		                                                      GreenRef<const GreenNode> argumentList,
		                                                      std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenTemplateNameSyntax>(
				std::array<GreenRef<const GreenNode>, 2>{ std::move(identifier), std::move(argumentList) },
				std::move(diagnostics)
			);
		}

		const GreenToken *identifier() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenNode *argumentList() const { return slot(1); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenTemplateNameSyntax, 2)
	};

	// 'where' '(' expression ')'
	class GreenConstraintClauseSyntax final : public GreenNodeN<GreenConstraintClauseSyntax, 4> {
	public:
		static GreenRef<const GreenConstraintClauseSyntax> create(GreenRef<const GreenToken> kwWhere,
		                                                          GreenRef<const GreenToken> lparen,
		                                                          GreenRef<const GreenNode> condition,
		                                                          GreenRef<const GreenToken> rparen,
		                                                          std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenConstraintClauseSyntax>(
				std::array<GreenRef<const GreenNode>, 4>{ std::move(kwWhere), std::move(lparen), std::move(condition), std::move(rparen) },
				std::move(diagnostics)
			);
		}

		const GreenToken *kwWhere() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenToken *lparen() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenNode *condition() const { return slot(2); }
		const GreenToken *rparen() const { return static_cast<const GreenToken *>(slot(3)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenConstraintClauseSyntax, 4)
	};

	// scopedName? '$' IDENTIFIER? templateArgs? — e.g. $T, Number $T, $F<$, int>
	// The identifier is null for an unnamed slot ('$') inside another type variable's argument list.
	class GreenTypeVariableSyntax final : public GreenNodeN<GreenTypeVariableSyntax, 4> {
	public:
		static GreenRef<const GreenTypeVariableSyntax> create(GreenRef<const GreenNode> constraint,
		                                                      GreenRef<const GreenToken> dollar,
		                                                      GreenRef<const GreenToken> identifier,
		                                                      GreenRef<const GreenNode> argumentList,
		                                                      std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenTypeVariableSyntax>(
				std::array<GreenRef<const GreenNode>, 4>{ std::move(constraint), std::move(dollar), std::move(identifier), std::move(argumentList) },
				std::move(diagnostics)
			);
		}

		const GreenNode *constraint() const { return slot(0); }
		const GreenToken *dollar() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenToken *identifier() const { return static_cast<const GreenToken *>(slot(2)); }
		const GreenNode *argumentList() const { return slot(3); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenTypeVariableSyntax, 4)
	};

	// type '.' IDENTIFIER
	class GreenQualifiedNameSyntax final : public GreenNodeN<GreenQualifiedNameSyntax, 3> {
	public:
		static GreenRef<const GreenQualifiedNameSyntax> create(GreenRef<const GreenNode> left,
		                                                       GreenRef<const GreenToken> dot,
		                                                       GreenRef<const GreenNode> right,
		                                                       std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenQualifiedNameSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(left), std::move(dot), std::move(right) },
				std::move(diagnostics)
			);
		}

		const GreenNode *left() const { return slot(0); }
		const GreenToken *dot() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenNode *right() const { return slot(2); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenQualifiedNameSyntax, 3)
	};

	// type '[' ( expression | range ) ']'
	class GreenPackIndexTypeSyntax final : public GreenNodeN<GreenPackIndexTypeSyntax, 4> {
	public:
		static GreenRef<const GreenPackIndexTypeSyntax> create(GreenRef<const GreenNode> pack,
		                                                       GreenRef<const GreenToken> lbracket,
		                                                       GreenRef<const GreenNode> index,
		                                                       GreenRef<const GreenToken> rbracket,
		                                                       std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenPackIndexTypeSyntax>(
				std::array<GreenRef<const GreenNode>, 4>{ std::move(pack), std::move(lbracket), std::move(index), std::move(rbracket) },
				std::move(diagnostics)
			);
		}

		const GreenNode *pack() const { return slot(0); }
		const GreenToken *lbracket() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenNode *index() const { return slot(2); }
		const GreenToken *rbracket() const { return static_cast<const GreenToken *>(slot(3)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenPackIndexTypeSyntax, 4)
	};

    // 'concept' IDENTIFIER templateParams '=' expression ';'
	class GreenConceptDeclarationSyntax final : public GreenNodeN<GreenConceptDeclarationSyntax, 6> {
	public:
		static GreenRef<const GreenConceptDeclarationSyntax> create(GreenRef<const GreenToken> kw,
		                                                            GreenRef<const GreenToken> identifier,
		                                                            GreenRef<const GreenNode> templateParams,
		                                                            GreenRef<const GreenToken> assign,
		                                                            GreenRef<const GreenNode> expression,
		                                                            GreenRef<const GreenToken> semicolon,
		                                                            std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenConceptDeclarationSyntax>(
				std::array<GreenRef<const GreenNode>, 6>{
					std::move(kw), std::move(identifier), std::move(templateParams), std::move(assign),
					std::move(expression), std::move(semicolon)
				},
				std::move(diagnostics)
			);
		}

		const GreenToken *kw() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenToken *identifier() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenNode *templateParams() const { return slot(2); }
		const GreenToken *assign() const { return static_cast<const GreenToken *>(slot(3)); }
		const GreenNode *expression() const { return slot(4); }
		const GreenToken *semicolon() const { return static_cast<const GreenToken *>(slot(5)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenConceptDeclarationSyntax, 6)
	};

    // 'where' ( '(' parameters? ')' )? requirementBlock
    class GreenWhereExpressionSyntax final : public GreenNodeN<GreenWhereExpressionSyntax, 5> {
    public:
        static GreenRef<const GreenWhereExpressionSyntax> create(GreenRef<const GreenToken> kw,
                                                                 GreenRef<const GreenToken> lparen,
                                                                 GreenRef<const GreenNodeList> parameters,
                                                                 GreenRef<const GreenToken> rparen,
                                                                 GreenRef<const GreenNode> requirementBlock,
                                                                 std::vector<Diagnostic *> diagnostics = {}) {
            return GreenCreationAccess::make<GreenWhereExpressionSyntax>(
                std::array<GreenRef<const GreenNode>, 5>{
                    std::move(kw), std::move(lparen), std::move(parameters), std::move(rparen),
                    std::move(requirementBlock)
                },
                std::move(diagnostics)
            );
        }

        const GreenToken *kwWhere() const { return static_cast<const GreenToken *>(slot(0)); }
        const GreenToken *lparen() const { return static_cast<const GreenToken *>(slot(1)); }
        const GreenNodeList *parameters() const { return static_cast<const GreenNodeList *>(slot(2)); }
        const GreenToken *rparen() const { return static_cast<const GreenToken *>(slot(3)); }
        const GreenNode *requirementBlock() const { return slot(4); }

    private:
        VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenWhereExpressionSyntax, 5)
    };

	// '{' requirement* '}'
	class GreenRequirementBlockSyntax final : public GreenNodeN<GreenRequirementBlockSyntax, 3> {
	public:
		static GreenRef<const GreenRequirementBlockSyntax> create(GreenRef<const GreenToken> lbrace,
		                                                          GreenRef<const GreenNodeList> requirements,
		                                                          GreenRef<const GreenToken> rbrace,
		                                                          std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenRequirementBlockSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(lbrace), std::move(requirements), std::move(rbrace) },
				std::move(diagnostics)
			);
		}

		const GreenToken *lbrace() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenNodeList *requirements() const { return static_cast<const GreenNodeList *>(slot(1)); }
		const GreenToken *rbrace() const { return static_cast<const GreenToken *>(slot(2)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenRequirementBlockSyntax, 3)
	};

    // expression ( '->' type )? ';'
    class GreenExpressionRequirementSyntax final : public GreenNodeN<GreenExpressionRequirementSyntax, 4> {
    public:
        static GreenRef<const GreenExpressionRequirementSyntax> create(GreenRef<const GreenNode> expression,
                                                                       GreenRef<const GreenToken> arrow,
                                                                       GreenRef<const GreenNode> resultType,
                                                                       GreenRef<const GreenToken> semicolon,
                                                                       std::vector<Diagnostic *> diagnostics = {}) {
            return GreenCreationAccess::make<GreenExpressionRequirementSyntax>(
                std::array<GreenRef<const GreenNode>, 4>{ std::move(expression), std::move(arrow), std::move(resultType), std::move(semicolon) },
                std::move(diagnostics)
            );
        }

        const GreenNode *expression() const { return slot(0); }
        const GreenToken *arrow() const { return static_cast<const GreenToken *>(slot(1)); }
        const GreenNode *resultType() const { return slot(2); }
        const GreenToken *semicolon() const { return static_cast<const GreenToken *>(slot(3)); }

    private:
        VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenExpressionRequirementSyntax, 4)
    };

    // '$' scopedName ';'
	class GreenAssociatedTypeRequirementSyntax final : public GreenNodeN<GreenAssociatedTypeRequirementSyntax, 3> {
	public:
		static GreenRef<const GreenAssociatedTypeRequirementSyntax> create(GreenRef<const GreenToken> dollar,
		                                                                   GreenRef<const GreenNode> name,
		                                                                   GreenRef<const GreenToken> semicolon,
		                                                                   std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenAssociatedTypeRequirementSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(dollar), std::move(name), std::move(semicolon) },
				std::move(diagnostics)
			);
		}

		const GreenToken *dollar() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenNode *name() const { return slot(1); }
	    const GreenToken *semicolon() const { return static_cast<const GreenToken *>(slot(2)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenAssociatedTypeRequirementSyntax, 3)
	};

    // 'fn' returnType scopedName '(' typeList? ')' ';'
    class GreenMethodRequirementSyntax final : public GreenNodeN<GreenMethodRequirementSyntax, 7> {
    public:
        static GreenRef<const GreenMethodRequirementSyntax> create(GreenRef<const GreenToken> kwFn,
                                                                   GreenRef<const GreenNode> returnType,
                                                                   GreenRef<const GreenNode> name,
                                                                   GreenRef<const GreenToken> lparen,
                                                                   GreenRef<const GreenNodeList> parameterTypes,
                                                                   GreenRef<const GreenToken> rparen,
                                                                   GreenRef<const GreenToken> semicolon,
                                                                   std::vector<Diagnostic *> diagnostics = {}) {
            return GreenCreationAccess::make<GreenMethodRequirementSyntax>(
                std::array<GreenRef<const GreenNode>, 7>{
                    std::move(kwFn), std::move(returnType), std::move(name), std::move(lparen), std::move(parameterTypes), std::move(rparen),
                    std::move(semicolon)
                },
                std::move(diagnostics)
            );
        }

        const GreenToken *kwFn() const { return static_cast<const GreenToken *>(slot(0)); }
        const GreenNode *returnType() const { return slot(1); }
        const GreenNode *name() const { return slot(2); }
        const GreenToken *lparen() const { return static_cast<const GreenToken *>(slot(3)); }
        const GreenNodeList *parameterTypes() const { return static_cast<const GreenNodeList *>(slot(4)); }
        const GreenToken *rparen() const { return static_cast<const GreenToken *>(slot(5)); }
        const GreenToken *semicolon() const { return static_cast<const GreenToken *>(slot(6)); }

    private:
        VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenMethodRequirementSyntax, 7)
    };

	// expression '.' ( IDENTIFIER templateArgs? )
	class GreenMemberAccessExpressionSyntax final : public GreenNodeN<GreenMemberAccessExpressionSyntax, 3> {
	public:
		static GreenRef<const GreenMemberAccessExpressionSyntax> create(GreenRef<const GreenNode> expression,
		                                                                GreenRef<const GreenToken> dot,
		                                                                GreenRef<const GreenNode> name,
		                                                                std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenMemberAccessExpressionSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(expression), std::move(dot), std::move(name) },
				std::move(diagnostics)
			);
		}

		const GreenNode *expression() const { return slot(0); }
		const GreenToken *dot() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenNode *name() const { return slot(2); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenMemberAccessExpressionSyntax, 3)
	};

	// operand '...'
	class GreenPackExpansionSyntax final : public GreenNodeN<GreenPackExpansionSyntax, 2> {
	public:
		static GreenRef<const GreenPackExpansionSyntax> create(GreenRef<const GreenNode> operand,
		                                                       GreenRef<const GreenToken> ellipsis,
		                                                       std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenPackExpansionSyntax>(
				std::array<GreenRef<const GreenNode>, 2>{ std::move(operand), std::move(ellipsis) },
				std::move(diagnostics)
			);
		}

		const GreenNode *operand() const { return slot(0); }
		const GreenToken *ellipsis() const { return static_cast<const GreenToken *>(slot(1)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenPackExpansionSyntax, 2)
	};

	// '(' '...' binaryOp unary ')'
	class GreenLeftFoldExpressionSyntax final : public GreenNodeN<GreenLeftFoldExpressionSyntax, 5> {
	public:
		static GreenRef<const GreenLeftFoldExpressionSyntax> create(GreenRef<const GreenToken> lparen,
		                                                            GreenRef<const GreenToken> ellipsis,
		                                                            GreenRef<const GreenToken> op,
		                                                            GreenRef<const GreenNode> operand,
		                                                            GreenRef<const GreenToken> rparen,
		                                                            std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenLeftFoldExpressionSyntax>(
				std::array<GreenRef<const GreenNode>, 5>{ std::move(lparen), std::move(ellipsis), std::move(op), std::move(operand), std::move(rparen) },
				std::move(diagnostics)
			);
		}

		const GreenToken *lparen() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenToken *ellipsis() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenToken *op() const { return static_cast<const GreenToken *>(slot(2)); }
		const GreenNode *operand() const { return slot(3); }
		const GreenToken *rparen() const { return static_cast<const GreenToken *>(slot(4)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenLeftFoldExpressionSyntax, 5)
	};

	// '(' unary binaryOp '...' ( binaryOp unary )? ')'
	class GreenRightFoldExpressionSyntax final : public GreenNodeN<GreenRightFoldExpressionSyntax, 7> {
	public:
		static GreenRef<const GreenRightFoldExpressionSyntax> create(GreenRef<const GreenToken> lparen,
		                                                             GreenRef<const GreenNode> operand,
		                                                             GreenRef<const GreenToken> op,
		                                                             GreenRef<const GreenToken> ellipsis,
		                                                             GreenRef<const GreenToken> secondOp,
		                                                             GreenRef<const GreenNode> secondOperand,
		                                                             GreenRef<const GreenToken> rparen,
		                                                             std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenRightFoldExpressionSyntax>(
				std::array<GreenRef<const GreenNode>, 7>{
					std::move(lparen), std::move(operand), std::move(op), std::move(ellipsis), std::move(secondOp), std::move(secondOperand), std::move(rparen)
				},
				std::move(diagnostics)
			);
		}

		const GreenToken *lparen() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenNode *operand() const { return slot(1); }
		const GreenToken *op() const { return static_cast<const GreenToken *>(slot(2)); }
		const GreenToken *ellipsis() const { return static_cast<const GreenToken *>(slot(3)); }
		const GreenToken *secondOp() const { return static_cast<const GreenToken *>(slot(4)); }
		const GreenNode *secondOperand() const { return slot(5); }
		const GreenToken *rparen() const { return static_cast<const GreenToken *>(slot(6)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenRightFoldExpressionSyntax, 7)
	};

	// '(' ( binaryOp | '!' | '~' ) ')'
	class GreenOperatorReferenceExpressionSyntax final : public GreenNodeN<GreenOperatorReferenceExpressionSyntax, 3> {
	public:
		static GreenRef<const GreenOperatorReferenceExpressionSyntax> create(GreenRef<const GreenToken> lparen,
		                                                                     GreenRef<const GreenToken> op,
		                                                                     GreenRef<const GreenToken> rparen,
		                                                                     std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenOperatorReferenceExpressionSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(lparen), std::move(op), std::move(rparen) },
				std::move(diagnostics)
			);
		}

		const GreenToken *lparen() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenToken *op() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenToken *rparen() const { return static_cast<const GreenToken *>(slot(2)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenOperatorReferenceExpressionSyntax, 3)
	};

    // 'operator' overloadableOp
    // closeToken is set for '[]', '[]=' and '()'. assign is set only for '[]='.
    class GreenOperatorNameSyntax final : public GreenNodeN<GreenOperatorNameSyntax, 4> {
    public:
        static GreenRef<const GreenOperatorNameSyntax> create(GreenRef<const GreenToken> kwOperator,
                                                              GreenRef<const GreenToken> op,
                                                              GreenRef<const GreenToken> closeToken,
                                                              GreenRef<const GreenToken> assign,
                                                              std::vector<Diagnostic *> diagnostics = {}) {
            return GreenCreationAccess::make<GreenOperatorNameSyntax>(
                std::array<GreenRef<const GreenNode>, 4>{ std::move(kwOperator), std::move(op), std::move(closeToken), std::move(assign) },
                std::move(diagnostics)
            );
        }

        const GreenToken *kwOperator() const { return static_cast<const GreenToken *>(slot(0)); }
        const GreenToken *op() const { return static_cast<const GreenToken *>(slot(1)); }
        const GreenToken *closeToken() const { return static_cast<const GreenToken *>(slot(2)); }
        const GreenToken *assign() const { return static_cast<const GreenToken *>(slot(3)); }

    private:
        VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenOperatorNameSyntax, 4)
    };

	// logic_or? '..' logic_or?
	class GreenRangeExpressionSyntax final : public GreenNodeN<GreenRangeExpressionSyntax, 3> {
	public:
		static GreenRef<const GreenRangeExpressionSyntax> create(GreenRef<const GreenNode> lower,
		                                                         GreenRef<const GreenToken> dotDot,
		                                                         GreenRef<const GreenNode> upper,
		                                                         std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenRangeExpressionSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(lower), std::move(dotDot), std::move(upper) },
				std::move(diagnostics)
			);
		}

		const GreenNode *lower() const { return slot(0); }
		const GreenToken *dotDot() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenNode *upper() const { return slot(2); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenRangeExpressionSyntax, 3)
	};

	// '(' ')' | '(' templateArg ',' ( templateArg ( ',' templateArg )* ','? )? ')'
	class GreenPackLiteralExpressionSyntax final : public GreenNodeN<GreenPackLiteralExpressionSyntax, 3> {
	public:
		static GreenRef<const GreenPackLiteralExpressionSyntax> create(GreenRef<const GreenToken> lparen,
		                                                               GreenRef<const GreenNodeList> elements,
		                                                               GreenRef<const GreenToken> rparen,
		                                                               std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenPackLiteralExpressionSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(lparen), std::move(elements), std::move(rparen) },
				std::move(diagnostics)
			);
		}

		const GreenToken *lparen() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenNodeList *elements() const { return static_cast<const GreenNodeList *>(slot(1)); }
		const GreenToken *rparen() const { return static_cast<const GreenToken *>(slot(2)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenPackLiteralExpressionSyntax, 3)
	};

	// 'comptime' ( typeVariable '...'? | type '...'? IDENTIFIER ) '=' expression ';'
	// A type binder's name lives in its TypeVariableSyntax, so 'identifier' is null for it.
	class GreenComptimeVariableDeclarationSyntax final : public GreenNodeN<GreenComptimeVariableDeclarationSyntax, 7> {
	public:
		static GreenRef<const GreenComptimeVariableDeclarationSyntax> create(GreenRef<const GreenToken> kwComptime,
		                                                                     GreenRef<const GreenNode> type,
		                                                                     GreenRef<const GreenToken> ellipsis,
		                                                                     GreenRef<const GreenToken> identifier,
		                                                                     GreenRef<const GreenToken> assign,
		                                                                     GreenRef<const GreenNode> initializer,
		                                                                     GreenRef<const GreenToken> semicolon,
		                                                                     std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenComptimeVariableDeclarationSyntax>(
				std::array<GreenRef<const GreenNode>, 7>{
					std::move(kwComptime), std::move(type), std::move(ellipsis), std::move(identifier), std::move(assign), std::move(initializer),
					std::move(semicolon)
				},
				std::move(diagnostics)
			);
		}

		const GreenToken *kwComptime() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenNode *type() const { return slot(1); }
		const GreenToken *ellipsis() const { return static_cast<const GreenToken *>(slot(2)); }
		const GreenToken *identifier() const { return static_cast<const GreenToken *>(slot(3)); }
		const GreenToken *assign() const { return static_cast<const GreenToken *>(slot(4)); }
		const GreenNode *initializer() const { return slot(5); }
		const GreenToken *semicolon() const { return static_cast<const GreenToken *>(slot(6)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenComptimeVariableDeclarationSyntax, 7)
	};

	// 'comptime' 'if' '(' expression ')' statement ( 'else' statement )?
	class GreenComptimeIfStatementSyntax final : public GreenNodeN<GreenComptimeIfStatementSyntax, 8> {
	public:
		static GreenRef<const GreenComptimeIfStatementSyntax> create(GreenRef<const GreenToken> kwComptime,
		                                                             GreenRef<const GreenToken> kwIf,
		                                                             GreenRef<const GreenToken> lparen,
		                                                             GreenRef<const GreenNode> condition,
		                                                             GreenRef<const GreenToken> rparen,
		                                                             GreenRef<const GreenNode> statement,
		                                                             GreenRef<const GreenToken> kwElse,
		                                                             GreenRef<const GreenNode> elseStatement,
		                                                             std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenComptimeIfStatementSyntax>(
				std::array<GreenRef<const GreenNode>, 8>{
					std::move(kwComptime), std::move(kwIf), std::move(lparen), std::move(condition), std::move(rparen), std::move(statement), std::move(kwElse),
					std::move(elseStatement)
				},
				std::move(diagnostics)
			);
		}

		const GreenToken *kwComptime() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenToken *kwIf() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenToken *lparen() const { return static_cast<const GreenToken *>(slot(2)); }
		const GreenNode *condition() const { return slot(3); }
		const GreenToken *rparen() const { return static_cast<const GreenToken *>(slot(4)); }
		const GreenNode *statement() const { return slot(5); }
		const GreenToken *kwElse() const { return static_cast<const GreenToken *>(slot(6)); }
		const GreenNode *elseStatement() const { return slot(7); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenComptimeIfStatementSyntax, 8)
	};

	// 'comptime' 'for' '(' ( typeVariable | type IDENTIFIER ) 'in' ( range | expression ) ')' statement
	// A type binder's name lives in its TypeVariableSyntax, so 'identifier' is null for it.
	class GreenComptimeForStatementSyntax final : public GreenNodeN<GreenComptimeForStatementSyntax, 9> {
	public:
		static GreenRef<const GreenComptimeForStatementSyntax> create(GreenRef<const GreenToken> kwComptime,
		                                                              GreenRef<const GreenToken> kwFor,
		                                                              GreenRef<const GreenToken> lparen,
		                                                              GreenRef<const GreenNode> type,
		                                                              GreenRef<const GreenToken> identifier,
		                                                              GreenRef<const GreenToken> kwIn,
		                                                              GreenRef<const GreenNode> source,
		                                                              GreenRef<const GreenToken> rparen,
		                                                              GreenRef<const GreenNode> statement,
		                                                              std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenComptimeForStatementSyntax>(
				std::array<GreenRef<const GreenNode>, 9>{
					std::move(kwComptime), std::move(kwFor), std::move(lparen), std::move(type), std::move(identifier), std::move(kwIn), std::move(source),
					std::move(rparen), std::move(statement)
				},
				std::move(diagnostics)
			);
		}

		const GreenToken *kwComptime() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenToken *kwFor() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenToken *lparen() const { return static_cast<const GreenToken *>(slot(2)); }
		const GreenNode *type() const { return slot(3); }
		const GreenToken *identifier() const { return static_cast<const GreenToken *>(slot(4)); }
		const GreenToken *kwIn() const { return static_cast<const GreenToken *>(slot(5)); }
		const GreenNode *source() const { return slot(6); }
		const GreenToken *rparen() const { return static_cast<const GreenToken *>(slot(7)); }
		const GreenNode *statement() const { return slot(8); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenComptimeForStatementSyntax, 9)
	};

	// 'comptime' block
	class GreenComptimeBlockStatementSyntax final : public GreenNodeN<GreenComptimeBlockStatementSyntax, 2> {
	public:
		static GreenRef<const GreenComptimeBlockStatementSyntax> create(GreenRef<const GreenToken> kwComptime,
		                                                                GreenRef<const GreenNode> block,
		                                                                std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenComptimeBlockStatementSyntax>(
				std::array<GreenRef<const GreenNode>, 2>{ std::move(kwComptime), std::move(block) },
				std::move(diagnostics)
			);
		}

		const GreenToken *kwComptime() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenNode *block() const { return slot(1); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenComptimeBlockStatementSyntax, 2)
	};

	// 'comptime' 'match' '(' ( type | expression ) ')' '{' matchArm ( ',' matchArm )* ','? '}'
	class GreenComptimeMatchExpressionSyntax final : public GreenNodeN<GreenComptimeMatchExpressionSyntax, 8> {
	public:
		static GreenRef<const GreenComptimeMatchExpressionSyntax> create(GreenRef<const GreenToken> kwComptime,
		                                                                 GreenRef<const GreenToken> kwMatch,
		                                                                 GreenRef<const GreenToken> lparen,
		                                                                 GreenRef<const GreenNode> subject,
		                                                                 GreenRef<const GreenToken> rparen,
		                                                                 GreenRef<const GreenToken> lbrace,
		                                                                 GreenRef<const GreenNodeList> arms,
		                                                                 GreenRef<const GreenToken> rbrace,
		                                                                 std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenComptimeMatchExpressionSyntax>(
				std::array<GreenRef<const GreenNode>, 8>{
					std::move(kwComptime), std::move(kwMatch), std::move(lparen), std::move(subject), std::move(rparen), std::move(lbrace), std::move(arms),
					std::move(rbrace)
				},
				std::move(diagnostics)
			);
		}

		const GreenToken *kwComptime() const { return static_cast<const GreenToken *>(slot(0)); }
		const GreenToken *kwMatch() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenToken *lparen() const { return static_cast<const GreenToken *>(slot(2)); }
		const GreenNode *subject() const { return slot(3); }
		const GreenToken *rparen() const { return static_cast<const GreenToken *>(slot(4)); }
		const GreenToken *lbrace() const { return static_cast<const GreenToken *>(slot(5)); }
		const GreenNodeList *arms() const { return static_cast<const GreenNodeList *>(slot(6)); }
		const GreenToken *rbrace() const { return static_cast<const GreenToken *>(slot(7)); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenComptimeMatchExpressionSyntax, 8)
	};

	// pattern '=>' expression
	class GreenComptimeMatchArmSyntax final : public GreenNodeN<GreenComptimeMatchArmSyntax, 3> {
	public:
		static GreenRef<const GreenComptimeMatchArmSyntax> create(GreenRef<const GreenNode> pattern,
		                                                          GreenRef<const GreenToken> arrow,
		                                                          GreenRef<const GreenNode> expression,
		                                                          std::vector<Diagnostic *> diagnostics = {}) {
			return GreenCreationAccess::make<GreenComptimeMatchArmSyntax>(
				std::array<GreenRef<const GreenNode>, 3>{ std::move(pattern), std::move(arrow), std::move(expression) },
				std::move(diagnostics)
			);
		}

		const GreenNode *pattern() const { return slot(0); }
		const GreenToken *arrow() const { return static_cast<const GreenToken *>(slot(1)); }
		const GreenNode *expression() const { return slot(2); }

	private:
		VELA_GREEN_NODE_CTOR_AND_FRIENDS(GreenComptimeMatchArmSyntax, 3)
	};
} // namespace vela::parse

#endif //VELA_GREEN_NONTERMINALS_H