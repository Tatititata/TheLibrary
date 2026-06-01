#include "lib_string.h"

void *lib_memset(void *str, int c, lib_size_t n) {
  unsigned char *ptr = (unsigned char *)str;
  unsigned char ch = (unsigned char)c;
  for (lib_size_t i = 0; i < n; i++) {
    ptr[i] = ch;
  }
  return str;
}