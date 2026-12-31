#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer.h"
#include "token.h"

typedef struct {
  const char *name;
  token_type_t type;
} keyword_t;

static const keyword_t keywords[] = {
    {"break", TOKEN_BREAK},   {"continue", TOKEN_CONTINUE},
    {"elif", TOKEN_ELIF},     {"else", TOKEN_ELSE},
    {"for", TOKEN_FOR},       {"if", TOKEN_IF},
    {"match", TOKEN_MATCH},   {"extern", TOKEN_EXTERN},
    {"import", TOKEN_IMPORT}, {"pub", TOKEN_PUB},
    {"false", TOKEN_FALSE},   {"nil", TOKEN_NIL},
    {"true", TOKEN_TRUE},     {"proc", TOKEN_PROC},
    {"return", TOKEN_RETURN}, {"asm", TOKEN_ASM},
    {"uninit", TOKEN_UNINIT}, {"volatile", TOKEN_VOLATILE},
    {"in", TOKEN_IN},         {"record", TOKEN_RECORD}};

int get_keyword_token(const char *identifier) {
  for (size_t i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
    if (strcmp(identifier, keywords[i].name) == 0) {
      return keywords[i].type;
    }
  }
  return -1;
}

lexer_t *lexer_create(char *source) {
  lexer_t *lexer = malloc(sizeof(lexer_t));
  lexer->source = source;
  lexer->line = 1;
  lexer->column = 1;
  lexer->position = 0;
  return lexer;
}

void lexer_free(lexer_t *lexer) {
  lexer->source = NULL;
  lexer->line = 1;
  lexer->column = 1;
  lexer->position = 0;
}

static bool is_eof(lexer_t *lexer) {
  return lexer->source[lexer->position] == '\0';
}

// Returns the current character without advancing the lexer.
static char peek_unbounded(lexer_t *lexer) {
  return lexer->source[lexer->position];
}

// Consumes the current character and advances the lexer to the next character.
static char advance(lexer_t *lexer) {
  if (is_eof(lexer))
    return '\0';
  char ch = peek_unbounded(lexer);
  lexer->position++;
  return ch;
}

static token_t *create_token(lexer_t *lexer, token_type_t type, size_t length) {
  token_t *token = malloc(sizeof(token_t));
  if (!token) {
    // End the program if memory allocation fails.
    perror("Failed to allocate memory for token");
    exit(1);
  }

  char *source_ptr = lexer->source + lexer->position - length;
  token->value = source_ptr;
  token->length = length;
  token->type = type;
  token->line = lexer->line;
  token->column = lexer->column;
  return token;
}

static token_t *lex_identifier(lexer_t *lexer) {
  size_t starting_position = lexer->position - 1;
  char ch;
  while ((ch = peek_unbounded(lexer)) != '\0' && (isalnum(ch) || ch == '_')) {
    advance(lexer);
  }
  size_t length = lexer->position - starting_position;
  char *label = malloc(sizeof(char) * length + 1);
  strncpy(label, &lexer->source[starting_position], length);
  label[length] = '\0';

  int keyword_token = get_keyword_token(label);
  return create_token(
      lexer, keyword_token > -1 ? keyword_token : TOKEN_IDENTIFIER, length);
}

token_t *lexer_next_token(lexer_t *lexer) {
  char ch;
  while ((ch = advance(lexer)) != '\0') {
    if (ch == '\n') {
      return create_token(lexer, TOKEN_NEWLINE, 1);
    }

    // Skip whitespace characters
    // '\n' is handled separately above.
    if (isspace(ch)) {
      while (peek_unbounded(lexer) != '\0' && isspace(peek_unbounded(lexer))) {
        advance(lexer);
      }
      continue;
    }

    // Parsing identifiers
    if (isalpha(ch) || ch == '_') {
      return lex_identifier(lexer);
    }

    // Parse numbers

    switch (ch) {
    case '(':
      return create_token(lexer, TOKEN_LPAREN, 1);
    case ')':
      return create_token(lexer, TOKEN_RPAREN, 1);
    case '{':
      return create_token(lexer, TOKEN_LBRACE, 1);
    case '}':
      return create_token(lexer, TOKEN_RBRACE, 1);
    case '[':
      return create_token(lexer, TOKEN_LBRACKET, 1);
    case ']':
      return create_token(lexer, TOKEN_RBRACKET, 1);
    case ',':
      return create_token(lexer, TOKEN_COMMA, 1);
    case '.':
      // TODO: Add other dot cases
      return create_token(lexer, TOKEN_DOT, 1);
    case ':':
      switch (peek_unbounded(lexer)) {
      case ':':
        advance(lexer);
        return create_token(lexer, TOKEN_COLON_COLON, 2);
      case '=':
        advance(lexer);
        return create_token(lexer, TOKEN_COLON_EQ, 2);
      }
      return create_token(lexer, TOKEN_COLON, 1);
    case '-':
      switch (peek_unbounded(lexer)) {
      case '>':
        advance(lexer);
        return create_token(lexer, TOKEN_ARROW, 2);
      }
      return create_token(lexer, TOKEN_MINUS, 1);
    case '+':
      return create_token(lexer, TOKEN_PLUS, 1);
    case '*':
      return create_token(lexer, TOKEN_STAR, 1);
    case '/':
      return create_token(lexer, TOKEN_SLASH, 1);
    case '%':
      return create_token(lexer, TOKEN_PERCENT, 1);
    case '&':
      switch (peek_unbounded(lexer)) {
      case '&':
        advance(lexer);
        return create_token(lexer, TOKEN_AMPERSAND_AMPERSAND, 2);
      }
      return create_token(lexer, TOKEN_AMPERSAND, 1);
    case '|':
      switch (peek_unbounded(lexer)) {
      case '|':
        advance(lexer);
        return create_token(lexer, TOKEN_PIPE_PIPE, 2);
      }
      return create_token(lexer, TOKEN_PIPE, 1);
    case '^':
      return create_token(lexer, TOKEN_CARET, 1);
    case '~':
      return create_token(lexer, TOKEN_TILDE, 1);
    case '!':
      switch (peek_unbounded(lexer)) {
      case '=':
        advance(lexer);
        return create_token(lexer, TOKEN_NEQ, 2);
      }
      return create_token(lexer, TOKEN_BANG, 1);
    case '=':
      switch (peek_unbounded(lexer)) {
      case '=':
        advance(lexer);
        return create_token(lexer, TOKEN_EQ_EQ, 2);
      }
      return create_token(lexer, TOKEN_EQ, 1);
    case '<':
      switch (peek_unbounded(lexer)) {
      case '=':
        advance(lexer);
        return create_token(lexer, TOKEN_LESS_EQ, 2);
      case '<':
        advance(lexer);
        return create_token(lexer, TOKEN_SHIFT_LEFT, 2);
      }
      return create_token(lexer, TOKEN_LESS, 1);
    case '>':
      switch (peek_unbounded(lexer)) {
      case '=':
        advance(lexer);
        return create_token(lexer, TOKEN_GREATER_EQ, 2);
      case '<':
        advance(lexer);
        return create_token(lexer, TOKEN_SHIFT_RIGHT, 2);
      }
      return create_token(lexer, TOKEN_GREATER, 1);
    case '#':
      return create_token(lexer, TOKEN_HASH, 1);
    }
  }
  return create_token(lexer, TOKEN_EOF, 1);
}
