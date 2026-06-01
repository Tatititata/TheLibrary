#include "lib_string.h"

char *lib_strrchr(const char *str, int c) {
  char *ptr1 = (char *)str;
  char *ptr2 = lib_NULL;
  while (*ptr1) {
    if (*ptr1 == c) {
      ptr2 = ptr1;
    }
    ptr1++;
  }
  return (*ptr1 == c) ? ptr1 : ptr2;
}

// Выполняет поиск последнего вхождения символа c (беззнаковый тип) в строке,
// на которую указывает аргумент str.
