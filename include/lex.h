#ifndef LEX_H
#define LEX_H

#include <stdint.h>

typedef enum {
    TOK_EOF,
    TOK_IDENT,
    TOK_KEYWORD,
	TOK_LITERAL,
	TOK_OP,
	TOK_PUNC,
	TOK_ATTRIBUTE,		// since C23
    TOK_NEWLINE,
    TOK_COMMENT,
    TOK_UNKNOWN
} TokenType;

typedef enum{
	KWRD_ALIGNAS, 		// since C23
	KWRD_ALIGNOF, 		// since C23
	KWRD_AUTO,
	KWRD_BOOL,			// since C23
	KWRD_BREAK,
	KWRD_CASE,
	KWRD_CHAR,
	KWRD_CONST,
	KWRD_CONSTEXPR,		// since C23
	KWRD_CONTINUE,
	KWRD_DEFAULT,
	KWRD_DO,
	KWRD_DOUBLE,
	KWRD_ELSE,
	KWRD_ENUM,
	KWRD_EXTERN,
	KWRD_FALSE,			// since C23
	KWRD_FLOAT,
	KWRD_FOR,
	KWRD_GOTO,
	KWRD_IF,
	KWRD_INLINE,		// since C99
	KWRD_INT,
	KWRD_LONG,
	KWRD_NULLPTR,		// since C23
	KWRD_REGISTER,
	KWRD_RESTRICT,		// since C99
	KWRD_RETURN,
	KWRD_SHORT,
	KWRD_SIGNED,
	KWRD_SIZEOF,
	KWRD_STATIC,
	KWRD_STATICASSERT,	// since C23
	KWRD_STRUCT,
	KWRD_SWITCH,
	KWRD_THREADLOCAL,	// since C23
	KWRD_TRUE,			// since C23
	KWRD_TYPEDEF,
	KWRD_TYPEOF,		// since C23
	KWRD_TYPEOFUNEQUAL,	// since C23
	KWRD_UNION,
	KWRD_UNSIGNED,
	KWRD_VOID,
	KWRD_VOLATILE,
	KWRD_WHILE,

	// Underscored keywords
	KWRD_UALIGNAS,		// since C11, deprecated in C23
	KWRD_UALIGNOF,		// since C11, deprecated in C23
	KWRD_UATOMIC,		// since C11,
	KWRD_UBITINT,		// since C23,
	KWRD_UBOOL,			// since C99, deprecated in C23
	KWRD_UCOMPLEX,		// since C99,
	KWRD_UDECIMAL128,	// since C23, requires dependency
	KWRD_UDECIMAL32,	// since C23, requires dependency
	KWRD_UDECIMAL64,	// since C23, requires dependency
	KWRD_UGENERIC,		// since C11, used in macros
	KWRD_UIMAGINARY,	// since C99,
	KWRD_UNORETURN,		// since C11, deprecated in C23
	KWRD_USTATICASSERT,	// since C11, deprecated in C23
	KWRD_UTHREADLOCAL,	// since C11, deprecated in C23

	// Kern-extended keywords
	KWRD_ASM,
} Keyword;

typedef enum{
	MAC_DEFINE,
	MAC_UNDEF,
	MAC_INCLUDE,
	MAC_IF,
	MAC_IFDEF,
	MAC_IFNDEF,
	MAC_ELSE,
	MAC_ELIF,
	MAC_ENDIF,
	MAC_ERROR,
	MAC_PRAGMA,
	MAC_WARNING,	// since C23
	MAC_EMBED,		// since C23
	MAC_UPRAGMA,	// since C23, uses underscore instead of hash
} MacroType;

typedef enum{
	LIT_INT,
	LIT_FLOAT,
	LIT_CHAR,
	LIT_STRING
} LiteralType;

typedef enum{
	OP_ASG,
	OP_ASGPLUS,
	OP_ASGMINUS,
	OP_ASGMUL,
	OP_ASGDIV,
	OP_ASGMOD,
	OP_ASGBITAND,
	OP_ASGBITOR,
	OP_ASGBITXOR,
	OP_ASGBITSHL,
	OP_ASGBITSHR,
	OP_INCR,			// prefixed or postfixed
	OP_DECR,			// prefixed or postfixed
	OP_PLUS,			// add or unary positive
	OP_MINUS,			// sub or unary negative
	OP_STAR,			// mul or dereference
	OP_DIV,
	OP_MOD,
	OP_AMP,				// bitwise and or reference
	OP_BITNOT,
	OP_BITOR,
	OP_BITXOR,
	OP_BITSHL,
	OP_BITSHR,
	OP_LOGNOT,
	OP_LOGAND,
	OP_LOGOR,
	OP_EQ,
	OP_NEQ,
	OP_LT,
	OP_LTE,
	OP_GT,
	OP_GTE,
	OP_DOT,				// object member
	OP_ARROW,			// pointer member
	OP_OBJPTR,			// pointer of object member ".*"
	OP_PTRPTR,			// pointer to pointer member "->*"
	OP_QUESTIONMARK,

	// Kern-extended operators
	OP_RANGE,			// ..
	OP_RANGEINCL,		// ..=
	OP_SPACESHIP		// <=>
} OperatorType;

typedef enum{
	PUNC_SEMICOLON,
	PUNC_BRACEL,
	PUNC_BRACER,
	PUNC_BRACKL,
	PUNC_BRACKR,
	PUNC_PARENL,
	PUNC_PARENR,
	PUNC_HASH
} PuncType;

typedef union{
	Keyword keyword;
	LiteralType literal;
	OperatorType operator;	
	PuncType punc;
} TokenLiteral;

typedef struct {
    TokenType type;
	TokenLiteral token_literal;
    size_t src_start;
    size_t src_len;
    int line;
    int col;
} Token;

typedef struct {
    const char *source;
    size_t src_pos;
    size_t src_len;
    int src_line;
    int src_col;
} Lexer;

typedef struct {
    Token* data;
    size_t len;
    size_t cap;
} TokenStream;

Lexer init_lex(const char *source);

char peek_char(Lexer* lexer);

void advance(Lexer* lexer);

void skip_nontokens(Lexer* lexer);

Token next_token(Lexer *lexer);

void detect_number(Lexer *lexer);

void detect_ident(Lexer *lexer);

void init_tokstream(TokenStream* ts);

void push_tokstream(TokenStream* ts, Token tok);

void free_tokstream(TokenStream* ts);

#endif