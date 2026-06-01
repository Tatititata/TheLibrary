
#include <math.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include <wchar.h>

#include "lib_string.h"

typedef struct {
  int minus, plus, space, sharp, zero, width, precision, is_precision_set;
  char length;
  char current;
} Params;

int lib_sprintf(char *str, const char *format, ...);

void print_int(Params params, char *buff, va_list args);
void print_oct(Params params, char *buff, va_list args);
void print_float(Params params, char *buff, va_list args);
void print_hex(Params params, char *buff, va_list args, int size);
void print_unsigned(Params params, char *buff, va_list args);
void print_wchar(Params params, char *buff, wchar_t w_c);
void print_simple_char(Params params, char *buff, char c);
void print_char(Params params, char *buff, va_list args);
void print_string(Params params, char *buff, va_list args);
void print_e(Params params, char *buff, va_list args);
void process_mantiss(Params params, char *buff, int pow, char sign);
void print_gG(Params params, char *buff, va_list args);
void print_pointer(Params params, char *buff, va_list args);

const char *scan_params(const char *format, Params *params);
const char *scan_flags(const char *format, Params *params);
const char *scan_width(const char *format, Params *params, va_list args);
const char *scan_precision(const char *format, Params *params, va_list args);
const char *scan_length(const char *format, Params *params);
void scan_specifier(Params params, va_list args, char *buff);

int lib_atoi(const char *str);
int lib_is_digit(const char c);
void num_to_str(int64_t value, char *buff, int base, int size);
void float_to_str(long double value, char *buff, Params params);
void delete_zeroes(Params params, char *str);
void lib_move_string(char *str);
void e_to_str(Params params, char *buff, long double val);