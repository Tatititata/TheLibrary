#include "lib_string.h"

char *lib_strstr(const char *str, const char *pattern) {
  if (*pattern == '\0') {
    return (char *)str;
  }
  char *ptr = lib_NULL;
  lib_size_t l = lib_strlen(pattern);
  int *pi = malloc(l * sizeof(lib_size_t));
  if (pi) {
    *pi = 0;
    lib_size_t i = 0, j = 1;
    while (j < l) {
      if (pattern[i] == pattern[j]) {
        pi[j] = i + 1;
        i++;
        j++;
      } else {
        if (i == 0) {
          pi[j] = 0;
          j++;
        } else
          i = pi[i - 1];
      }
    }
    lib_size_t len = lib_strlen(str);
    i = 0, j = 0;
    int iteration = 1;
    while (i < len && iteration) {
      if (str[i] == pattern[j]) {
        i++;
        j++;
        if (j == l) {
          iteration = 0;
          ptr = (char *)str + i - j;  // pattern found
        }
      } else {
        if (j > 0)
          j = pi[j - 1];
        else {
          i++;
          if (i == len) iteration = 0;  // no pattern
        }
      }
    }
    free(pi);
  }
  return ptr;
}

// Находит первое вхождение всей строки needle (не включая завершающий нулевой
// символ), которая появляется в строке pattern.
