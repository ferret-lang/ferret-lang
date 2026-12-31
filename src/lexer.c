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

static int get_keyword_token(const char *identifier, size_t length) {
  for (size_t i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
    if (strlen(keywords[i].name) == length &&
        strncmp(identifier, keywords[i].name, length) == 0) {
      return keywords[i].type;
    }
  }
  return -1;
}

lexer_t *lexer_create(char *source) {
  lexer_t *lexer = malloc(sizeof(lexer_t));
  if (!lexer) {
    // End the program if memory allocation fails.
    perror("Failed to allocate memory for lexer");
    exit(1);
  }
  lexer->source = source;
  lexer->line = 0;
  lexer->column = 0;
  lexer->position = 0;
  return lexer;
}

void lexer_free(lexer_t *lexer) { free(lexer); }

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
  if (ch == '\n') {
    lexer->line++;
    lexer->column = 0;
  } else {
    lexer->column++;
  }
  return ch;
}

// Creates a new token with the given type and length, and sets its value to
// point to the corresponding substring in the source code.
static token_t *create_token(lexer_t *lexer, token_type_t type, size_t length,
                             size_t line, size_t column) {
  token_t *token = malloc(sizeof(token_t));
  if (!token) {
    // End the program if memory allocation fails.
    perror("Failed to allocate memory for token");
    exit(1);
  }

  token->value = lexer->source + lexer->position - length;
  token->length = length;
  token->type = type;
  token->line = line;
  token->column = column;
  return token;
}

// Lexes an identifier or keyword. Identifiers can contain letters, digits, and
// underscores, but cannot start with a digit. Keywords are reserved words in
// the language that have special meaning and cannot be used as identifiers.
static token_t *lex_identifier(lexer_t *lexer, size_t line, size_t column) {
  size_t starting_position = lexer->position - 1;
  char ch;
  while ((ch = peek_unbounded(lexer)) != '\0' &&
         (isalnum((unsigned char)ch) || ch == '_')) {
    advance(lexer);
  }

  size_t length = lexer->position - starting_position;
  int keyword = get_keyword_token(lexer->source + starting_position, length);
  token_type_t type = keyword > -1 ? (token_type_t)keyword : TOKEN_IDENTIFIER;
  return create_token(lexer, type, length, line, column);
}

// Lexes a string literal. String literals are enclosed in double quotes and can
// contain any characters except for unescaped double quotes and newlines. If a
// string literal is not properly terminated, an error message is printed and
// the program exits.
static token_t *lex_string(lexer_t *lexer, size_t line, size_t column) {
  size_t starting_position = lexer->position - 1;
  char ch;
  while ((ch = peek_unbounded(lexer)) != '\0' && ch != '"' && ch != '\n') {
    advance(lexer);
  }
  if (peek_unbounded(lexer) == '"') {
    advance(lexer);
  } else {
    fprintf(stderr, "Error: Unterminated string at line %llu, column %llu\n",
            (unsigned long long)line + 1, (unsigned long long)column + 1);
    exit(1);
  }
  size_t length = lexer->position - starting_position;
  return create_token(lexer, TOKEN_STRING, length, line, column);
}

// Lexes a number literal. Number literals can be integers or floating-point
// numbers. If a number literal is not properly formatted, an error message is
// printed and the program exits.
static token_t *lex_numbers(lexer_t *lexer, size_t line, size_t column) {
  size_t starting_position = lexer->position - 1;
  bool is_float = false;
  char ch;
  while ((ch = peek_unbounded(lexer)) != '\0' &&
         (isdigit((unsigned char)ch) || ch == '.')) {
    if (ch == '.') {
      if (is_float) {
        fprintf(stderr,
                "Error: Invalid number format at line %llu, column %llu\n",
                (unsigned long long)lexer->line + 1,
                (unsigned long long)lexer->column + 1);
        exit(1);
      }
      is_float = true;
    }
    advance(lexer);
  }
  size_t length = lexer->position - starting_position;
  return create_token(lexer, is_float ? TOKEN_FLOAT : TOKEN_INTEGER, length,
                      line, column);
}

token_t *lexer_next_token(lexer_t *lexer) {
  for (;;) {
    // Skip horizontal whitespace. Newlines are emitted as tokens.
    while (!is_eof(lexer) && peek_unbounded(lexer) != '\n' &&
           isspace((unsigned char)peek_unbounded(lexer))) {
      advance(lexer);
    }

    if (is_eof(lexer)) {
      return create_token(lexer, TOKEN_EOF, 0, lexer->line, lexer->column);
    }

    // Positions are captured before consuming the token's first character.
    size_t line = lexer->line;
    size_t column = lexer->column;
    char ch = advance(lexer);

    if (ch == '\n') {
      return create_token(lexer, TOKEN_NEWLINE, 1, line, column);
    }

    if (ch == '"') {
      return lex_string(lexer, line, column);
    }

    if (isdigit((unsigned char)ch)) {
      return lex_numbers(lexer, line, column);
    }

    if (isalpha((unsigned char)ch) || ch == '_') {
      return lex_identifier(lexer, line, column);
    }

    switch (ch) {
    case '(':
      return create_token(lexer, TOKEN_LPAREN, 1, line, column);
    case ')':
      return create_token(lexer, TOKEN_RPAREN, 1, line, column);
    case '{':
      return create_token(lexer, TOKEN_LBRACE, 1, line, column);
    case '}':
      return create_token(lexer, TOKEN_RBRACE, 1, line, column);
    case '[':
      return create_token(lexer, TOKEN_LBRACKET, 1, line, column);
    case ']':
      return create_token(lexer, TOKEN_RBRACKET, 1, line, column);
    case ',':
      return create_token(lexer, TOKEN_COMMA, 1, line, column);
    case '.':
      switch (peek_unbounded(lexer)) {
      case '.':
        advance(lexer);
        return create_token(lexer, TOKEN_DOT_DOT, 2, line, column);
      case '*':
        advance(lexer);
        return create_token(lexer, TOKEN_DOT_STAR, 2, line, column);
      }
      return create_token(lexer, TOKEN_DOT, 1, line, column);
    case ':':
      switch (peek_unbounded(lexer)) {
      case ':':
        advance(lexer);
        return create_token(lexer, TOKEN_COLON_COLON, 2, line, column);
      case '=':
        advance(lexer);
        return create_token(lexer, TOKEN_COLON_EQ, 2, line, column);
      }
      return create_token(lexer, TOKEN_COLON, 1, line, column);
    case '-':
      switch (peek_unbounded(lexer)) {
      case '>':
        advance(lexer);
        return create_token(lexer, TOKEN_ARROW, 2, line, column);
      }
      return create_token(lexer, TOKEN_MINUS, 1, line, column);
    case '+':
      return create_token(lexer, TOKEN_PLUS, 1, line, column);
    case '*':
      return create_token(lexer, TOKEN_STAR, 1, line, column);
    case '/':
      return create_token(lexer, TOKEN_SLASH, 1, line, column);
    case '%':
      return create_token(lexer, TOKEN_PERCENT, 1, line, column);
    case '&':
      switch (peek_unbounded(lexer)) {
      case '&':
        advance(lexer);
        return create_token(lexer, TOKEN_AMPERSAND_AMPERSAND, 2, line, column);
      }
      return create_token(lexer, TOKEN_AMPERSAND, 1, line, column);
    case '|':
      switch (peek_unbounded(lexer)) {
      case '|':
        advance(lexer);
        return create_token(lexer, TOKEN_PIPE_PIPE, 2, line, column);
      }
      return create_token(lexer, TOKEN_PIPE, 1, line, column);
    case '^':
      return create_token(lexer, TOKEN_CARET, 1, line, column);
    case '~':
      return create_token(lexer, TOKEN_TILDE, 1, line, column);
    case '!':
      switch (peek_unbounded(lexer)) {
      case '=':
        advance(lexer);
        return create_token(lexer, TOKEN_NEQ, 2, line, column);
      }
      return create_token(lexer, TOKEN_BANG, 1, line, column);
    case '=':
      switch (peek_unbounded(lexer)) {
      case '=':
        advance(lexer);
        return create_token(lexer, TOKEN_EQ_EQ, 2, line, column);
      }
      return create_token(lexer, TOKEN_EQ, 1, line, column);
    case '<':
      switch (peek_unbounded(lexer)) {
      case '=':
        advance(lexer);
        return create_token(lexer, TOKEN_LESS_EQ, 2, line, column);
      case '<':
        advance(lexer);
        return create_token(lexer, TOKEN_SHIFT_LEFT, 2, line, column);
      }
      return create_token(lexer, TOKEN_LESS, 1, line, column);
    case '>':
      switch (peek_unbounded(lexer)) {
      case '=':
        advance(lexer);
        return create_token(lexer, TOKEN_GREATER_EQ, 2, line, column);
      case '>':
        advance(lexer);
        return create_token(lexer, TOKEN_SHIFT_RIGHT, 2, line, column);
      }
      return create_token(lexer, TOKEN_GREATER, 1, line, column);
    case '#':
      return create_token(lexer, TOKEN_HASH, 1, line, column);
    }

    fprintf(stderr, "Error: Unknown character '%c' at line %llu, column %llu\n",
            ch, (unsigned long long)line + 1, (unsigned long long)column + 1);
    exit(1);
  }
}
