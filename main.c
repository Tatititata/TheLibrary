
#include <errno.h>
#include <locale.h>
#include <stdio.h>
#include <string.h>

#include "lib_sprintf.h"

int main() {
  char str1[1024];
  char str2[1024];

  const char *format = "%.4g";
  double val = 1000.101;

  lib_sprintf(str1, format, val), sprintf(str2, format, val);
  printf("%s\n", str1);
  printf("%s", str2);
}