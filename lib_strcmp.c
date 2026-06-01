#include "lib_string.h"

int lib_strcmp(const char *str1, const char *str2) {
  int result = 0;
  int done = 0;

  while (!done) {
    if (*str1 != *str2 || !(*str1 || *str2)) {
      result = (unsigned char)(*str1) - (unsigned char)(*str2);
      done = 1;
    } else {
      str1++;
      str2++;
    }
  }

  return (result < 0) ? -1 : (result > 0) ? 1 : 0;
}