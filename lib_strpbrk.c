#include "lib_string.h"

char *lib_strpbrk(const char *str, const char *pattern) {
  char *ptr = (char *)str;
  while (*ptr && !lib_strchr(pattern, *ptr)) ptr++;
  return (*ptr) ? ptr : lib_NULL;
}

// Находит первый символ в строке str, который соответствует любому символу,
// указанному в pattern.
