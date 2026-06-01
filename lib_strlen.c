#include "lib_string.h"

lib_size_t lib_strlen(const char *str) {
  lib_size_t size = 0;
  while (*str != '\0') {
    size++;
    str++;
  }
  return size;
}