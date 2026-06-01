#include "lib_string.h"

char *lib_strcat(char *dest, const char *src) {
  int dest_len = lib_strlen(dest);
  int i = 0;
  while (src[i]) {
    dest[dest_len + i] = src[i];
    i++;
  }
  dest[dest_len + i] = '\0';

  return dest;
}