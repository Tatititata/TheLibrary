#include "lib_string.h"

void *lib_trim(const char *src, const char *trim_chars) {
  char *result = NULL;
  if (src) {
    const char *start = src;
    const char *end = src + lib_strlen(src) - 1;
    while (*start && lib_strchr(trim_chars, *start)) start++;
    while (end >= start && lib_strchr(trim_chars, *end)) end--;
    lib_size_t length = end >= start ? (lib_size_t)(end - start + 1) : 0;
    result = (char *)malloc(length + 1);
    if (result) {
      if (length > 0) lib_strncpy(result, start, length);
      result[length] = '\0';
    }
  }
  return result;
}

// Возвращает новую строку, в которой удаляются все начальные и конечные
// вхождения набора заданных символов (trim_chars) из данной строки (src). В
// случае какой-либо ошибки следует вернуть значение NULL.
