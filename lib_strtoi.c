#include "lib_string.h"

int lib_strtoi(const char *str) {
  int result = 0;
  int sign = 1;
  while (*str == ' ') {
    str++;
  }

  if (*str == '-') {
    sign = -1;
    str++;
  } else if (*str == '+') {
    str++;
  }

  while (lib_is_digit(*str)) {
    result = result * 10 + (*str - '0');
    str++;
  }

  return result * sign;
}