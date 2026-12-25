# Vela — Language Grammar

```
program        := declaration* EOF ;
```


## Declarations

```
declaration    := structDecl | classDecl | funcDecl | varDecl
                 | conceptDecl | comptimeVarDecl
                 | namespaceDecl | usingDecl ;

structDecl     := "struct" IDENTIFIER templateHead? constraintClause? "{" member* "}" ;
classDecl      := "class" IDENTIFIER templateHead? constraintClause? "{" member* "}" ;
funcDecl       := "fn" returnType funcName templateParams? "(" parameters? ")" constraintClause? block ;
funcName       := IDENTIFIER | operatorName ;
operatorName   := "operator" overloadableOp ;
overloadableOp := binaryOp | "!" | "~" | "[" "]" "="? | "(" ")" ;
varDecl        := type IDENTIFIER ( "=" expression )? ";" ;

member         := classDecl | structDecl | funcDecl | ctorDecl | field | staticMember | comptimeVarDecl ;
ctorDecl       := "ctor" templateParams? "(" parameters? ")" constraintClause? block ;
staticMember   := "static" ( varDecl | funcDecl ) ;
field          := type "..."? IDENTIFIER ";" ;

templateHead   := templateParams
                 | templateArgs ;
```


## Namespaces

```
namespaceDecl  := "namespace" namespaceName "{" declaration* "}" ;
usingDecl      := "using" namespaceName ";" ;

namespaceName  := IDENTIFIER ( "::" IDENTIFIER )* ;
```


## Templates

```
templateParams := "<" templateParam ( "," templateParam )* ">" ;
templateParam  := typeVariable "..."? ( "=" templateArg )?
                 | type "..."? IDENTIFIER ( "=" templateArg )? ;

templateArgs   := "<" templateArg ( "," templateArg )* ">" ;
templateArg    := ( type | bitwise_or ) "..."? ;

constraintClause    := "where" "(" expression ")" ;
```


## Concepts

```
conceptDecl    := "concept" IDENTIFIER templateParams "=" expression ";" ;

whereExpr      := "where" ( "(" parameters? ")" )? "{" requirement* "}" ;

requirement    := methodReq | typeReq | exprReq ;
typeReq        := "$" scopedName ";" ;

methodReq      := "fn" returnType scopedName "(" typeList? ")" ";" ;
exprReq        := expression ( "->" type )? ";" ;

typeList       := type ( "," type )* ;
```


## Statements

```
statement       := exprStmt
                  | ifStmt
                  | forStmt
                  | whileStmt
                  | returnStmt
                  | comptimeIf
                  | comptimeFor
                  | comptimeBlock
                  | block ;

exprStmt       := expression ";" ;
ifStmt         := "if" "(" expression ")" statement ( "else" statement )? ;
forStmt        := "for" "(" ( varDecl | exprStmt | ";" ) expression? ";" expression? ")" statement ;
whileStmt      := "while" "(" expression ")" statement ;
returnStmt     := "return" expression? ";" ; 

block          := "{" ( varDecl | comptimeVarDecl | statement )* "}" ;
```


## Comptime

```
comptimeVarDecl := "comptime" ( typeVariable "..."? | type "..."? IDENTIFIER ) "=" expression ";" ;

comptimeIf     := "comptime" "if" "(" expression ")" statement ( "else" statement )? ;
comptimeFor    := "comptime" "for" "(" ( typeVariable | type IDENTIFIER ) "in" ( range | expression ) ")" statement ;
comptimeBlock  := "comptime" block ;

comptimeMatch  := "comptime" "match" "(" ( type | expression ) ")" "{" matchArm ( "," matchArm )* ","? "}" ;
matchArm       := pattern "=>" expression ;
pattern        := type | expression ;
```


## Expressions

```
expression     := assignment ;

assignment     := conditional ( "=" assignment )? ;
conditional    := logic_or ( "?" expression ":" conditional )? ;

logic_or       := logic_and ( "||" logic_and )* ;
logic_and      := equality ( "&&" equality )* ;
equality       := comparison ( ( "!=" | "==" ) comparison )* ;
comparison     := bitwise_or ( ( ">" | ">=" | "<" | "<=" ) bitwise_or )* ;
bitwise_or     := bitwise_xor ( "|" bitwise_xor )* ;
bitwise_xor    := bitwise_and ( "^" bitwise_and )* ;
bitwise_and    := shift ( "&" shift )* ;
shift          := term ( ( "<<" | ">>" ) term )* ;
term           := factor ( ( "-" | "+" ) factor )* ;
factor         := unary ( ( "/" | "*" | "%" ) unary )* ;

unary          := ( "!" | "~" | "-" ) unary | call ;
call           := primary ( "(" arguments? ")"
                           | "." IDENTIFIER templateArgs?
                           | "[" ( expression | range ) "]" )* ;

primary        := "true" | "false" | "null" | "this"
                 | INT | FLOAT | STRING
                 | scopedName
                 | "(" expression ")"
                 | objectCreation
                 | arrayCreation
                 | foldExpr
                 | operatorRef
                 | packLiteral
                 | comptimeMatch
                 | whereExpr ;
```



## Creation

```
objectCreation      := scopedName fieldInitializer
                        | "new" scopedName "(" arguments? ")" fieldInitializer?
                        | "new" scopedName fieldInitializer ;
arrayCreation       := "new" ( primitiveType | scopedName ) "[" expression "]" arrayInitializer? ;
 
fieldInitializer    := "{" fieldInits? "}" ;
arrayInitializer    := "{" ( expression ( "," expression )* ","? )? "}" ;
```



## Packs and Folds

```
foldExpr       := "(" "..." binaryOp unary ")"
                 | "(" unary binaryOp "..." ( binaryOp unary )? ")" ;

operatorRef    := "(" ( binaryOp | "!" | "~" ) ")" ;

binaryOp       := "+" | "-" | "*" | "/" | "%"
                 | "&" | "|" | "^" | "<<" | ">>"
                 | "&&" | "||" | "==" | "!=" | "<" | ">" | "<=" | ">=" ;

packLiteral    := "(" ")"
                 | "(" templateArg "," ( templateArg ( "," templateArg )* ","? )? ")" ;

range          := logic_or? ".." logic_or? ;
```


## Utility

```
returnType     := type | "void" ;
type           := typeAtom ( "[" ( expression | range ) "]" )? ( "[" "]" )? ;
typeAtom       := primitiveType | scopedName | typeVariable ;
scopedName     := IDENTIFIER templateArgs? ( "::" IDENTIFIER templateArgs? )* ;
typeVariable   := scopedName? "$" IDENTIFIER? templateArgs? ;
primitiveType  := "int" | "float" | "bool" | "string" ;

parameters     := parameter ( "," parameter )* ;
parameter      := type "..."? IDENTIFIER ;
arguments      := argument ( "," argument )* ;
argument       := expression "..."? ;

fieldInits     := fieldInit ( "," fieldInit )* ","? ;
fieldInit      := IDENTIFIER "=" expression ; 
```


## Lexical Grammar

```
INT            := DIGIT+ ;
FLOAT          := DIGIT+ "." DIGIT+ ;
STRING         := "\"" <any char except "\"">* "\"" ;
IDENTIFIER     := ( ALPHA ( ALPHA | DIGIT )* ) - KEYWORD;
ALPHA          := "a" ... "z" | "A" ... "Z" | "_" ;
DIGIT          := "0" ... "9";

KEYWORD        := "struct" | "class" | "ctor" | "fn" | "if" | "else"
                 | "for" | "while" | "return" | "true" | "false"
                 | "null" | "this" | "new" 
                 | "void" | "static" | "operator"
                 | "comptime" | "concept" | "where" | "in" | "match"
                 | "using" | "namespace"
                 | primitiveType ;

PUNCTUATION    := "(" | ")" | "{" | "}" | "[" | "]" | "," | ";" | "."
                 | "+" | "-" | "*" | "/" | "%" | "!" | "~"
                 | "&" | "|" | "^" | "<" | ">" | "="
                 | "&&" | "||" | "==" | "!=" | "<=" | ">=" | "<<"
                 | "..." | ".." | "->" | "=>" | "$" | ":" | "::" | "?" ;
```


## Trivia

```
WHITESPACE     := " " | "\t" | "\r" | "\n" ;
COMMENT        := LINE_COMMENT | BLOCK_COMMENT ;

LINE_COMMENT   := "//" <any char except "\n">* ;
BLOCK_COMMENT  := "/*" <any char>* "*/" ;
```