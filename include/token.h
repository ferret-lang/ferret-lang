#ifndef __TOKEN_H
#define __TOKEN_H

#include <stddef.h>

typedef enum token_type_t {
  // States
  TOKEN_EOF,

  // Punctuation
  TOKEN_NEWLINE,
  TOKEN_LPAREN,
  TOKEN_RPAREN,
  TOKEN_LBRACE,
  TOKEN_RBRACE,
  TOKEN_LBRACKET,
  TOKEN_RBRACKET,
  TOKEN_COMMA,
  TOKEN_DOT,
  TOKEN_DOT_DOT,
  TOKEN_DOT_STAR,
  TOKEN_COLON,
  TOKEN_COLON_COLON,
  TOKEN_COLON_EQ,
  TOKEN_ARROW,
  TOKEN_PLUS,
  TOKEN_MINUS,
  TOKEN_STAR,
  TOKEN_SLASH,
  TOKEN_PERCENT,
  TOKEN_AMPERSAND,
  TOKEN_AMPERSAND_AMPERSAND,
  TOKEN_PIPE,
  TOKEN_PIPE_PIPE,
  TOKEN_CARET,
  TOKEN_TILDE,
  TOKEN_BANG,
  TOKEN_NEQ,
  TOKEN_EQ,
  TOKEN_EQ_EQ,
  TOKEN_LESS,
  TOKEN_LESS_EQ,
  TOKEN_SHIFT_LEFT,
  TOKEN_GREATER,
  TOKEN_GREATER_EQ,
  TOKEN_SHIFT_RIGHT,
  TOKEN_HASH,

  // Identifiers
  TOKEN_IDENTIFIER,
  TOKEN_INTEGER,
  TOKEN_FLOAT,
  TOKEN_STRING,

  // Control flow tokens
  TOKEN_BREAK,
  TOKEN_CONTINUE,
  TOKEN_ELIF,
  TOKEN_ELSE,
  TOKEN_FOR,
  TOKEN_IF,
  TOKEN_MATCH,

  // Declaration and visibility tokens
  TOKEN_EXTERN,
  TOKEN_IMPORT,
  TOKEN_PUB,

  // Value and literal tokens
  TOKEN_FALSE,
  TOKEN_NIL,
  TOKEN_TRUE,

  // Function and procedure tokens
  TOKEN_PROC,
  TOKEN_RETURN,

  // Assembly and memory-related tokens
  TOKEN_ASM,
  TOKEN_UNINIT,
  TOKEN_VOLATILE,

  // Data and iteration tokens
  TOKEN_IN,
  TOKEN_RECORD,
} token_type_t;

typedef struct token_t {
  // Information about the token.
  char *value;
  size_t length;
  token_type_t type;

  // Position in the source code.
  size_t line;
  size_t column;
} token_t;

// Prints the given token to stdout.
void token_println(token_t *token);

void token_free(token_t *token);

#endif
