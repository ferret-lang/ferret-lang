#include <stdio.h>
#include <stdlib.h>

#include "token.h"

static const char *token_type_to_string(token_type_t type) {
  switch (type) {
  case TOKEN_EOF:
    return "EOF";

  case TOKEN_NEWLINE:
  case TOKEN_LPAREN:
  case TOKEN_RPAREN:
  case TOKEN_LBRACE:
  case TOKEN_RBRACE:
  case TOKEN_LBRACKET:
  case TOKEN_RBRACKET:
  case TOKEN_COMMA:
  case TOKEN_DOT:
  case TOKEN_DOT_DOT:
  case TOKEN_DOT_STAR:
  case TOKEN_COLON:
  case TOKEN_COLON_COLON:
  case TOKEN_COLON_EQ:
  case TOKEN_ARROW:
  case TOKEN_PLUS:
  case TOKEN_MINUS:
  case TOKEN_STAR:
  case TOKEN_SLASH:
  case TOKEN_PERCENT:
  case TOKEN_AMPERSAND:
  case TOKEN_AMPERSAND_AMPERSAND:
  case TOKEN_PIPE:
  case TOKEN_PIPE_PIPE:
  case TOKEN_CARET:
  case TOKEN_TILDE:
  case TOKEN_BANG:
  case TOKEN_NEQ:
  case TOKEN_EQ:
  case TOKEN_EQ_EQ:
  case TOKEN_LESS:
  case TOKEN_LESS_EQ:
  case TOKEN_SHIFT_LEFT:
  case TOKEN_GREATER:
  case TOKEN_GREATER_EQ:
  case TOKEN_SHIFT_RIGHT:
  case TOKEN_HASH:
    return "Punctuation";

  case TOKEN_IDENTIFIER:
    return "Identifier";
  case TOKEN_BREAK:
  case TOKEN_CONTINUE:
  case TOKEN_ELIF:
  case TOKEN_ELSE:
  case TOKEN_FOR:
  case TOKEN_IF:
  case TOKEN_MATCH:
  case TOKEN_EXTERN:
  case TOKEN_IMPORT:
  case TOKEN_PUB:
  case TOKEN_NIL:
  case TOKEN_PROC:
  case TOKEN_RETURN:
  case TOKEN_ASM:
  case TOKEN_UNINIT:
  case TOKEN_VOLATILE:
  case TOKEN_IN:
  case TOKEN_RECORD:
    return "Keyword";

  case TOKEN_INTEGER:
  case TOKEN_FLOAT:
  case TOKEN_STRING:
  case TOKEN_FALSE:
  case TOKEN_TRUE:
    return "Literal";

  default:
    fprintf(stderr, "Error: Unknown token type %d\n", type);
    exit(1);
  }
}

void token_println(token_t *token) {
  switch (token->type) {
  case TOKEN_NEWLINE:
    printf("%s ;; '\\n'\n", token_type_to_string(token->type));
    break;
  default:
    printf("%s ;; '%.*s'\n", token_type_to_string(token->type),
           (int)token->length, token->value);
  }
}

void token_free(token_t *token) {
  if (token) {
    free(token);
  }
}
