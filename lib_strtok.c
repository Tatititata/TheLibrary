#include "lib_string.h"

char *lib_strtok(char *str, const char *delim) {
  static char *last_token = lib_NULL;

  if (str == lib_NULL) {
    str = last_token;
  }

  if (str == lib_NULL) {
    return lib_NULL;
  }

  while (*str && lib_strchr(delim, *str)) {
    str++;
  }

  if (*str == '\0') {
    last_token = lib_NULL;
    return lib_NULL;
  }

  char *token_start = str;

  while (*str && !lib_strchr(delim, *str)) {
    str++;
  }

  if (*str) {
    *str = '\0';
    last_token = str + 1;
  } else {
    last_token = lib_NULL;
  }

  return token_start;
}
