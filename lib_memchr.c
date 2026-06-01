#include "lib_string.h"

void *lib_memchr(const void *str, int c, lib_size_t n) {
  const unsigned char *p = (const unsigned char *)str;
  int flag = 0;
  void *res = lib_NULL;

  for (lib_size_t i = 0; i < n && !flag; i++) {
    if (*p == (unsigned char)c) {
      flag = 1;
      res = (void *)p;
    }
    p++;
  }
  return res;
}
