#include <stdlib.h>

#include "lib_string.h"

void *lib_insert(const char *src, const char *str, lib_size_t start_idx) {
  char *ptr = lib_NULL;

  if (src && str) {
    lib_size_t len_src = lib_strlen(src);
    lib_size_t len_str = lib_strlen(str);

    if (start_idx <= len_src) {
      lib_size_t new_len = len_src + len_str;
      ptr = malloc((new_len + 1) * sizeof(char));
      if (ptr) {
        const char *tmp = src;
        char *dst = ptr;

        while (tmp - src < (int)start_idx) {
          *dst++ = *tmp++;
        }

        tmp = str;
        while (*tmp) {
          *dst++ = *tmp++;
        }

        tmp = src + start_idx;
        while (*tmp) {
          *dst++ = *tmp++;
        }

        *dst = '\0';
      }
    }
  }

  return ptr;
}

// Возвращает новую строку, в которой указанная строка (str) вставлена
// в указанную позицию (start_index) в данной строке (src).
// В случае какой-либо ошибки следует вернуть значение NULL.
