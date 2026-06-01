#include "lib_string.h"

void *lib_memcpy(void *dest, const void *str, lib_size_t n) {
  const char *ptr = (const char *)str;
  char *dest_ptr = (char *)dest;

  while ((lib_size_t)(ptr - (const char *)str) < n) {
    *dest_ptr++ = *ptr++;
  }

  return dest;
}