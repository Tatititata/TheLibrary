#include "lib_string.h"

void *lib_strncpy(char *dest, const char *src, lib_size_t n) {
  char *tmp = (char *)dest;
  while (tmp - dest < (long)n) {
    *tmp++ = *src;
    if (*src) src++;
  }
  return dest;
}

// Копирует до n символов из строки, на которую указывает src, в dest.
