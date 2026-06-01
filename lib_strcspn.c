#include "lib_string.h"

lib_size_t lib_strcspn(const char *str1, const char *str2) {
  const char *ptr = str1;
  while (*ptr && !lib_strchr(str2, *ptr)) {
    ptr++;
  }
  return (lib_size_t)(ptr - str1);
}
