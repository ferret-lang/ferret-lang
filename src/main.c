#include <stdio.h>
#include <stdlib.h>

#include "lexer.h"
#include "token.h"

// Reads all input from stdin and returns it as a string.
char *read_all_stdin(void) {
  size_t size = 0;
  size_t capacity = 4096;
  char *buffer = malloc(sizeof(char) * capacity);
  if (!buffer)
    return NULL;

  int ch;
  while ((ch = fgetc(stdin)) != EOF) {
    if (size >= capacity - 1) {
      size_t new_capacity = capacity * 2;
      char *tmp_alloc = realloc(buffer, new_capacity);
      if (!tmp_alloc) {
        free(buffer);
        return NULL;
      }
      buffer = tmp_alloc;
      capacity = new_capacity;
    }
    buffer[size++] = ch;
  }
  if (ferror(stdin)) {
    free(buffer);
    return NULL;
  }

  buffer[size] = '\0';
  return buffer;
}

int main(void) {
  // Read the stdin input into a buffer.
  char *buffer = read_all_stdin();

  // Lex the input buffer.
  lexer_t *lexer = lexer_create(buffer);
  token_t *token;
  while ((token = lexer_next_token(lexer))->type != TOKEN_EOF) {
    token_println(token);
  }

  // Free allocated memory before exiting.
  lexer_free(lexer);
  free(buffer);
  return 0;
}
