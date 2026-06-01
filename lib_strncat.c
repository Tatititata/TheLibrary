#include "lib_string.h"

void *lib_strncat(char *dest, const char *src, lib_size_t n) {
  char *tmp = dest;
  const char *ptr = src;
  while (*tmp) tmp++;
  while (*ptr && ptr - src < (long)n) *tmp++ = *ptr++;
  *tmp = '\0';
  return dest;
}

// Добавляет строку, на которую указывает src, в конец строки,
// на которую указывает dest, длиной до n символов.
