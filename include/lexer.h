#ifndef __LEXER_H
#define __LEXER_H

#include <stddef.h>

#include "token.h"

typedef struct lexer_t {
  // Information about the source code being lexed.
  char *source;

  // Information about the current position in the source code.
  size_t line;
  size_t column;
  size_t position;
} lexer_t;

// Creates a new lexer from the given source code.
lexer_t *lexer_create(char *source);

// Frees the memory allocated for the given lexer.
void lexer_free(lexer_t *lexer);

// Gets the next token from the given lexer.
// Returns NULL if there are no more tokens.
token_t *lexer_next_token(lexer_t *lexer);

#endif
