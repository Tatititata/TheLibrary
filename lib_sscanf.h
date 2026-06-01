#ifndef LIB_SSCANF_H
#define LIB_SSCANF_H

#include <stdarg.h>

#include "lib_string.h"
#define lib_SIZE_MAX 256

typedef struct {
  char *str;
  int success;
  int flag;
} common;

typedef struct {
  int star;
  lib_size_t e;
  int sign;
  int i;
  int d;
  int x;
  int o;
  int p;
  int u;
  int base;
  char width[lib_SIZE_MAX];
  lib_size_t w;
  int h;
  int l;
  int L;
  int keep_going;
} specif;

long long is_oct(char c);
long long is_hex(char c);
long long is_blank(char c);
int lib_sscanf(const char *str, const char *format, ...);
long long str_to_int_ptr(char **str, specif *spec);
long long hexing(char **str, specif *spec, const common *all);

char *fill_specif(char *ptr, char **str, specif *spec, va_list *list,
                  common *all);
void parse(const char *string, const char *format, va_list *list, common *all);
void assume_int(long long n, specif *spec, va_list *list, common *all);
void assume_fl(long double ld, specif *spec, va_list *list, common *all);
void proceed_i_set_base(char **str, specif *spec, va_list *list, common *all);
void proceed_i(char **str, specif *spec, va_list *list, common *all);
void proceed_c(char **str, specif *spec, va_list *list, common *all);
void proceed_s(char **str, specif *spec, va_list *list, common *all);
void proceed_f(char **str, specif *spec, va_list *list, common *all);
void proceed_percent(char **str, common *all);
void extra(const char *ptr, specif *spec);
void set_width(char **str, specif *spec);
void fill_ints(const char *ptr, specif *spec);

long double strtold_ptr(char **str, specif *spec, common *all);
long double expo(char **str, specif *spec);
long double power_10(char **str, specif *spec, char sign);

#endif
