#include "lib_string.h"

int lib_strncmp(const char *str1, const char *str2, lib_size_t n) {
  while (*str1 && *str2 && n > 0 && *str1 == *str2) {
    str1++;
    str2++;
    n--;
  }
  return n == 0 ? 0 : (unsigned char)*str1 - (unsigned char)*str2;
}
