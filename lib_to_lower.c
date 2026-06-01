#include "lib_string.h"

void *lib_to_lower(const char *str) {
  char *ptr = (char *)str, *low_str = lib_NULL;
  lib_size_t len = (lib_strlen(str));
  low_str = (char *)malloc((len + 1) * sizeof(char));
  if (low_str) {
    while (*ptr) {
      if (*ptr >= 'A' && *ptr <= 'Z')
        *low_str++ = *ptr++ + 32;
      else
        *low_str++ = *ptr++;
    }
    *low_str = '\0';
  }
  return (low_str) ? low_str - len : low_str;
}

// Возвращает копию строки (str), преобразованной в нижний регистр.
// В случае какой-либо ошибки следует вернуть значение NULL.
