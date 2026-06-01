#include "lib_string.h"

char *lib_strchr(const char *str, int c) {
  char *ptr = (char *)str;
  unsigned char target = (unsigned char)c;
  int iteration = 1;

  while (*ptr && iteration) {
    if ((unsigned char)(*ptr) == target)
      iteration = 0;
    else
      ptr++;
  }

  return ((unsigned char)(*ptr) == target) ? ptr : lib_NULL;
}