#include "lib_string.h"

void *lib_to_upper(const char *str) {
  char *ptr = (char *)str, *upp_str = lib_NULL;
  lib_size_t len = (lib_strlen(str));
  upp_str = (char *)malloc((len + 1) * sizeof(char));
  if (upp_str) {
    while (*ptr) {
      if (*ptr >= 'a' && *ptr <= 'z')
        *upp_str++ = *ptr++ - 32;
      else
        *upp_str++ = *ptr++;
    }
    *upp_str = '\0';
  }
  return (upp_str) ? upp_str - len : upp_str;
}

// Возвращает копию строки (str), преобразованной в верхний регистр.
// В случае какой-либо ошибки следует вернуть значение NULL.
