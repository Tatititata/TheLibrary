#include "lib_sprintf.h"

#include "lib_string.h"

int lib_sprintf(char *str, const char *format, ...) {
  Params params = {0};
  va_list args;
  va_start(args, format);
  const char *str_begin = str;
  while (*format) {
    if (*format == '%') {
      format++;
      lib_memset(&params, 0, sizeof(params));

      format = scan_params(format, &params);
      format = scan_width(format, &params, args);
      format = scan_precision(format, &params, args);
      format = scan_length(format, &params);
      params.current = *format;
      format++;

      char buff[1024] = {'\0'};
      scan_specifier(params, args, buff);
      for (int i = 0; buff[i]; i++, str++) *str = buff[i];

      if (params.current == 'n') {
        int *res = va_arg(args, int *);
        *res = str - str_begin;
      }
    } else {
      *str++ = *format++;
    }
  }

  *str = '\0';
  va_end(args);
  return str - str_begin;
}

void scan_specifier(Params params, va_list args, char *buff) {
  if (params.current == 'd' || params.current == 'i') {
    print_int(params, buff, args);
  } else if (params.current == 'e' || params.current == 'E') {
    print_e(params, buff, args);
  } else if (params.current == 'f') {
    print_float(params, buff, args);
  } else if (params.current == 'g' || params.current == 'G') {
    print_gG(params, buff, args);
  } else if (params.current == 'o') {
    print_oct(params, buff, args);
  } else if (params.current == 's') {
    print_string(params, buff, args);
  } else if (params.current == 'u') {
    print_unsigned(params, buff, args);
  } else if (params.current == 'x') {
    print_hex(params, buff, args, 0);
  } else if (params.current == 'X') {
    print_hex(params, buff, args, 1);
  } else if (params.current == 'p') {
    print_pointer(params, buff, args);
  } else if (params.current == 'c') {
    print_char(params, buff, args);
  } else if (params.current == '%') {
    buff[0] = '%';
  }
}

const char *scan_params(const char *format, Params *params) {
  while (*format == '0' || *format == '+' || *format == '-' || *format == ' ' ||
         *format == '#') {
    switch (*format) {
      case '0':
        params->zero = 1;
        break;
      case '+':
        params->plus = 1;
        break;
      case '-':
        params->minus = 1;
        break;
      case '#':
        params->sharp = 1;
        break;
      case ' ':
        params->space = 1;
        break;
    }
    format++;
  }

  return format;
}

const char *scan_width(const char *format, Params *params, va_list args) {
  if (*format == '*') {
    params->width = va_arg(args, int);
    format++;
  } else if (lib_is_digit(*format)) {
    char num[256] = {0};
    int i = 0;
    while (lib_is_digit(*format)) {
      num[i] = *format;
      i++;
      format++;
    }
    num[i] = '\0';
    params->width = lib_strtoi(num);
  }
  return format;
}

const char *scan_precision(const char *format, Params *params, va_list args) {
  if (*format == '.') {
    params->is_precision_set = 1;
    format++;
    if (*format == '*') {
      params->precision = va_arg(args, int);
      format++;
    } else if (lib_is_digit(*format)) {
      char num[256] = {0};
      int i = 0;
      while (lib_is_digit(*format)) {
        num[i] = *format;
        i++;
        format++;
      }
      num[i] = '\0';
      params->precision = lib_strtoi(num);
    }
  }

  return format;
}

const char *scan_length(const char *format, Params *params) {
  switch (*format) {
    case 'h':
      params->length = 'h';
      format++;
      break;
    case 'l':
      params->length = 'l';
      format++;
      break;
    case 'L':
      params->length = 'L';
      format++;
      break;
  }
  return format;
}

void num_to_str(int64_t value, char *buff, int base, int size) {
  const char *digits;
  if (size == 0) {
    digits = "0123456789abcdef";
  } else if (size == 1) {
    digits = "0123456789ABCDEF";
  }

  char result[1024] = {'\0'};
  int is_negative = 0;
  int index = 0;
  if (value == 0) {
    result[index] = '0';
  }
  if (value < 0) {
    value = -value;
    is_negative = 1;
  }

  while (value > 0) {
    result[index++] = digits[value % base];
    value /= base;
  }

  if (is_negative) {
    result[index++] = '-';
  }
  for (int i = 0; i < index; i++) {
    buff[i] = result[index - 1 - i];
  }
  //	buff[index] = '\0';
}

void float_to_str(long double value, char *buff, Params params) {
  char result[1024] = {'\0'};
  int is_negative = 0;
  if (value < 0) {
    value = -value;
    is_negative = 1;
  }
  long long int_part = (long long)value;
  long double frac_part = value - int_part;

  if (params.precision == 0 && params.is_precision_set) {
    int_part = (long long)(value + 0.5);
    frac_part = 0;
  }
  if (int_part == 0) {
    buff[0] = '0';
  }
  if (params.current == 'g' || params.current == 'G') {
    params.precision--;
  }
  if (params.precision > 0) {
    for (int i = 0; i < params.precision; i++) {
      frac_part *= 10;
    }
    long long rounded_frac = roundl(frac_part);
    if (rounded_frac >= pow(10, params.precision)) {
      rounded_frac = 0;
      int_part += 1;
    }

    num_to_str(int_part, buff, 10, 0);
    lib_strcat(buff, ".");
    num_to_str(rounded_frac, result, 10, 0);
    int pos = 0;
    pos = (int)lib_strlen(result);
    for (int i = 0; pos < params.precision; i++, pos++) {
      lib_move_string(result);
      result[i] = '0';
    }
  } else {
    num_to_str(int_part, result, 10, is_negative);
  }
  if (is_negative) {
    lib_move_string(buff);
    buff[0] = '-';
  }
  lib_strcat(buff, result);
}

void lib_move_string(char *str) {
  int pos = (int)lib_strlen(str);
  str[pos + 1] = '\0';
  while (pos > 0) {
    str[pos] = str[pos - 1];
    pos--;
  }
}

void process_precision(Params params, char *buff) {
  char result[1024] = {'\0'};
  lib_size_t len = lib_strlen(buff);
  lib_size_t start_index = 0;
  if (buff[0] == '-') {
    result[0] = '-';
    len--;
    start_index = 1;
  }
  if (params.precision > (int)len) {
    lib_size_t index = start_index;
    for (; index < params.precision - len + start_index; index++) {
      result[index] = '0';
    }
    for (lib_size_t i = start_index; buff[i] != '\0'; i++, index++) {
      result[index] = buff[i];
    }
    lib_strcpy(buff, result);
  }
}

void process_params(Params params, char *buff) {
  char formatted[1024] = {'\0'};
  lib_size_t len = lib_strlen(buff);
  int is_negative = (buff[0] == '-');
  if (params.plus && params.current != 'u') {
    formatted[0] = is_negative ? '-' : '+';
    lib_strcpy(formatted + 1, is_negative ? buff + 1 : buff);
    lib_strcpy(buff, formatted);
  } else if (params.space && !is_negative && params.current != 'u') {
    formatted[0] = ' ';
    lib_strcpy(formatted + 1, buff);
    lib_strcpy(buff, formatted);
  }
  if (params.width > (int)len) {
    int fill_count = params.width - lib_strlen(buff);
    if (!params.minus) {
      lib_memset(formatted, params.zero ? '0' : ' ', fill_count);
      lib_strcpy(formatted + fill_count, buff);
    } else {
      lib_strcpy(formatted, buff);
      lib_memset(formatted + lib_strlen(formatted), ' ', fill_count);
    }
    lib_strcpy(buff, formatted);
  }
}

void print_int(Params params, char *buff, va_list args) {
  int64_t value = va_arg(args, int64_t);
  switch (params.length) {
    case 0:
      value = (int32_t)value;
      break;
    case 'h':
      value = (int16_t)value;
      break;
  }

  num_to_str(value, buff, 10, 0);
  process_precision(params, buff);
  process_params(params, buff);
}

void print_float(Params params, char *buff, va_list args) {
  long double val = 0;
  if (params.length == 'L') {
    val = va_arg(args, long double);
  } else {
    val = va_arg(args, double);
  }
  if (!params.is_precision_set) {
    params.precision = 6;
  }

  float_to_str(val, buff, params);
  process_params(params, buff);
}

void print_oct(Params params, char *buff, va_list args) {
  buff[0] = '0';

  uint64_t value = va_arg(args, uint64_t);
  char length = params.length;
  if (length == 'h') {
    value = (uint16_t)value;
  } else if (length == 'l') {
    value = (uint64_t)value;
  } else {
    value = (uint32_t)value;
  }
  num_to_str(value, buff + params.sharp, 8, 0);
  process_precision(params, buff);
  process_params(params, buff);
}

void print_hex(Params params, char *buff, va_list args, int size) {
  uint64_t value = va_arg(args, uint64_t);
  int index = 0;
  char length = params.length;
  if (length == 'h') {
    value = (uint16_t)value;
  } else if (length == 'l') {
    value = (uint64_t)value;
  } else {
    value = (uint32_t)value;
  }
  if (value == 0) {
    buff[0] = '0';
  }
  if (params.sharp && value != 0) {
    buff[0] = '0';
    if (size == 0) {
      buff[1] = 'x';
    } else {
      buff[1] = 'X';
    }
    index = 2;
  }
  num_to_str(value, buff + index, 16, size);
  process_precision(params, buff + index);
  process_params(params, buff);
}

void print_unsigned(Params params, char *buff, va_list args) {
  uint64_t value = va_arg(args, uint64_t);
  char length = params.length;
  if (length == 'h') {
    value = (uint16_t)value;
  } else if (length == 'l') {
    value = (uint64_t)value;
  } else {
    value = (uint32_t)value;
  }

  num_to_str(value, buff, 10, 0);
  process_precision(params, buff);
  process_params(params, buff);
}

void print_char(Params params, char *buff, va_list args) {
  if (params.length == 'l') {
    wchar_t w_c = va_arg(args, wchar_t);
    print_wchar(params, buff, w_c);
  } else {
    char c = va_arg(args, int);
    print_simple_char(params, buff, c);
  }
}

void print_wchar(Params params, char *buff, wchar_t w_c) {
  char temp[1024] = {'\0'};
  wcrtomb(temp, w_c, NULL);
  size_t len = lib_strlen(temp);

  if (!params.minus && params.width) {
    lib_memset(buff, ' ', params.width - len);
    lib_strcpy(buff + (params.width - len), temp);
  } else if (params.width) {
    lib_strcpy(buff, temp);
    lib_memset(buff + len, ' ', params.width - len);
    buff[params.width] = '\0';
  } else {
    lib_strcpy(buff, temp);
  }
}

void print_simple_char(Params params, char *buff, char c) {
  if (!params.minus && params.width) {
    int index = 0;
    while (index < params.width) {
      buff[index] = ' ';
      index++;
    }
    buff[index - 1] = c;
    buff[index] = '\0';
  } else if (params.width) {
    buff[0] = c;
    for (int i = 1; i < params.width; i++) {
      buff[i] = ' ';
    }
  } else {
    buff[0] = c;
  }
}

void print_string(Params params, char *buff, va_list args) {
  char temp[1024] = {'\0'};

  if (params.length == 'l') {
    const wchar_t *str = va_arg(args, wchar_t *);
    wcstombs(temp, str, 1024);
  } else {
    const char *str = va_arg(args, char *);
    lib_strcpy(temp, str);
  }
  if (params.is_precision_set) {
    temp[params.precision] = '\0';
  }
  int shift = params.width - (int)lib_strlen(temp);

  if (!params.minus && shift > 0) {
    lib_memset(buff, ' ', shift);
    lib_strcpy(buff + shift, temp);
  } else if (params.minus && shift > 0) {
    lib_strcpy(buff, temp);
    lib_memset(buff + lib_strlen(temp), ' ', shift);
  } else {
    lib_strcpy(buff, temp);
  }
}

void print_e(Params params, char *buff, va_list args) {
  long double val = 0;
  if (params.length == 'L') {
    val = va_arg(args, long double);
  } else {
    val = va_arg(args, double);
  }
  int pow = 0;
  char sign = (int)val == 0 ? '-' : '+';
  if ((int)val - val) {
    while ((int)val == 0) {
      pow++;
      val *= 10;
    }
  } else {
    sign = '+';
  }
  while ((int)val / 10 != 0) {
    val /= 10;
    pow++;
  }
  if (!params.is_precision_set) {
    params.precision = 6;
  }

  float_to_str(val, buff, params);
  process_mantiss(params, buff, pow, sign);
  process_params(params, buff);
}

void process_mantiss(Params params, char *buff, int pow, char sign) {
  int len = lib_strlen(buff);
  if (params.current == 'E' || params.current == 'G') {
    buff[len] = 'E';
  } else {
    buff[len] = 'e';
  }
  buff[len + 1] = sign;
  buff[len + 3] = pow % 10 + '0';
  pow /= 10;
  buff[len + 2] = pow % 10 + '0';
  buff[len + 4] = '\0';
}

int count_digits(int number) {
  number = abs(number);
  int count = 0;
  while (number > 0) {
    number /= 10;
    count++;
  }
  return count;
}

int count_zeroes(long double number) {
  int zeros = 0;
  int flag = 1;
  while (flag && number > 0) {
    number *= 10.0;
    if (number < 1.0) {
      zeros++;
    } else {
      flag = 0;
    }
    number -= (int)number;
  }
  return zeros;
}

void handle_negative(long double *num, int *is_negative) {
  if (*num < 0) {
    *num *= -1;
    *is_negative = 1;
  }
}

void process_large_number(long double num, Params params, char *buff,
                          int is_negative) {
  int pow = 0;
  char sign = (int)num == 0 ? '-' : '+';

  while ((int)num == 0) {
    pow++;
    num *= 10;
  }

  while ((int)num / 10 != 0) {
    num /= 10;
    pow++;
  }

  if (is_negative) {
    num *= -1;
  }

  float_to_str(num, buff, params);
  delete_zeroes(params, buff);
  process_mantiss(params, buff, pow, sign);
}

void process_small_number(long double num, Params params, char *buff,
                          int is_negative) {
  int flag = 0;
  int power = (int)log10(num);
  if (power < 0) {
    power = abs(power);
  }

  if (is_negative) {
    num *= -1;
  }

  if (params.precision == power + 1) {
    flag = 1;
  }

  if ((int)num == 0) {
    params.precision += count_zeroes(num) + 1;
  } else {
    params.precision -= count_digits((int)num) - 1;
  }

  float_to_str(num, buff, params);
  if (!flag) {
    delete_zeroes(params, buff);
  }
}

void print_gG(Params params, char *buff, va_list args) {
  long double num =
      (params.length == 'L') ? va_arg(args, long double) : va_arg(args, double);

  if (!params.is_precision_set) {
    params.precision = 6;
  }
  if (params.precision == 0) {
    params.precision = 1;
  }

  int is_negative = 0;
  handle_negative(&num, &is_negative);

  if ((num / pow(10, params.precision)) > 1 ||
      ((num * (pow(10, 4))) < 1 && (num * (pow(10, 21))) >= 1)) {
    if (num < 1 && params.precision <= 0) {
      params.precision = 4;
    }
    process_large_number(num, params, buff, is_negative);
  } else {
    process_small_number(num, params, buff, is_negative);
  }

  process_params(params, buff);
}

void print_pointer(Params params, char *buff, va_list args) {
  int64_t val = va_arg(args, int64_t);
  if (val != (int64_t)lib_NULL) {
    num_to_str(val, buff, 16, 0);

    process_precision(params, buff);
    for (int i = 0; i < 2; i++) {
      lib_move_string(buff);
    }
    buff[0] = '0';
    buff[1] = 'x';
    process_params(params, buff);
  } else {
    lib_strcat(buff, "(nil)");
  }
}

void delete_zeroes(Params params, char *str) {
  int pos = (int)lib_strlen(str) - 1;
  if (pos > 0) {
    while (str[pos] == '0') {
      if (!params.sharp) {
        str[pos] = '\0';
        pos -= 1;
      }
    }
    if (!params.sharp && str[pos] == '.') {
      str[pos] = '\0';
    }
  }
}