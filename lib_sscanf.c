#include "lib_sscanf.h"

int lib_sscanf(const char *str, const char *format, ...) {
  common all = {0};
  all.str = (char *)str;
  all.flag = 1;
  va_list list;
  va_start(list, format);
  if (lib_strchr(format, '%') && lib_strlen(str) > 0 &&
      lib_strlen(format) > 0) {
    parse(str, format, &list, &all);
  } else
    all.success = -1;
  va_end(list);
  return all.success;
}

void parse(const char *string, const char *format, va_list *list, common *all) {
  char *ptr = (char *)format;
  char *str = (char *)string;
  while (*ptr && *str && all->flag) {
    while (*str && is_blank(*str)) str++;
    while (*ptr && is_blank(*ptr)) ptr++;
    while (*ptr && *str && *ptr != '%' && all->flag) {
      if (*ptr != *str) {
        if (is_blank(*ptr))
          ptr++;
        else
          all->flag = 0;
      } else {
        ptr++;
        str++;
      }
    }
    if (*ptr) {
      specif spec = {0};
      ptr = fill_specif(ptr, &str, &spec, list, all);
    }
  }
}

char *fill_specif(char *ptr, char **str, specif *spec, va_list *list,
                  common *all) {
  spec->keep_going = 1;
  ptr++;
  while (*ptr && spec->keep_going && all->flag) {
    if (*ptr == 'c') {
      proceed_c(str, spec, list, all);
    } else if (*ptr == 's') {
      proceed_s(str, spec, list, all);
    } else if (lib_strchr("diopuxX", *ptr)) {
      fill_ints(ptr, spec);
      proceed_i_set_base(str, spec, list, all);
    } else if (lib_strchr("eEfgG", *ptr)) {
      proceed_f(str, spec, list, all);
    } else if (*ptr == 'n') {
      spec->o = 1;
      assume_int((*str) - all->str, spec, list, all);
      all->success--;
    } else if (*ptr == '%') {
      proceed_percent(str, all);
      spec->keep_going = 0;
    } else
      extra(ptr, spec);
    ptr++;
  }
  return ptr;
}

void proceed_percent(char **str, common *all) {
  while (**str && is_blank(**str)) (*str)++;
  if (**str == '%')
    (*str)++;
  else
    all->flag = 0;
}
void proceed_s(char **str, specif *spec, va_list *list, common *all) {
  set_width(str, spec);
  char *string = lib_NULL;
  if (!*str) all->flag = 0;
  if (all->flag) {
    if (!(spec->star)) {
      string = va_arg(*list, char *);
      while (**str && !is_blank(**str) && spec->w) {
        *string = **str;
        string++;
        (*str)++;
        spec->w--;
      }
      *string = '\0';
      all->success += 1;
    } else {
      while (**str && !is_blank(**str) && spec->w) {
        (*str)++;
        spec->w--;
      }
    }
  }
  spec->keep_going = 0;
}

void proceed_i_set_base(char **str, specif *spec, va_list *list, common *all) {
  set_width(str, spec);
  spec->e = 0;
  spec->base = 10;
  spec->sign = 1;
  if ((**str == '-' || **str == '+') && spec->e < spec->w) {
    spec->sign = (**str == '-') ? -1 : 1;
    (*str)++;
    spec->e++;
  }
  if (spec->x || spec->p) spec->base = 16;
  if (spec->i || spec->x || spec->p) {
    if (**str == '0') {
      spec->base = 8;
      (*str)++;
      spec->e++;
      if ((**str == 'x' || **str == 'X') && spec->e < spec->w) {
        spec->base = 16;
        (*str)++;
        spec->e++;
      }
    }
  } else if (spec->o) {
    spec->base = 8;
  }
  proceed_i(str, spec, list, all);
}

void proceed_i(char **str, specif *spec, va_list *list, common *all) {
  if (!spec->e) {
    if (spec->base == 10 && !lib_is_digit(**str)) all->flag = 0;
    if (spec->base == 8 && !is_oct(**str)) all->flag = 0;
    if (spec->base == 16 && !is_hex(**str)) all->flag = 0;
  }
  long long n = 0;
  if (spec->base == 8 && all->flag) {
    while (**str && is_oct(**str) && spec->e < spec->w) {
      n = n * spec->base + **str - '0';
      (*str)++;
      spec->e++;
    }
  } else if (spec->base == 16) {
    n = hexing(str, spec, all);
  } else {
    while ((**str) && lib_is_digit(**str) && spec->e < spec->w && all->flag) {
      n = n * spec->base + (**str - '0');
      (*str)++;
      spec->e++;
    }
  }
  if (spec->e == 0) all->flag = 0;
  assume_int(n, spec, list, all);
}

void assume_int(long long n, specif *spec, va_list *list, common *all) {
  if (all->flag) {
    if (!spec->star) {
      if (spec->p) {
        n = (spec->e > 16) ? 0xffffffffffffffffUL : (unsigned long)n;
        unsigned long *num = va_arg(*list, unsigned long *);
        *num = (unsigned long)n;
      } else if (spec->d || spec->i) {
        if (spec->h) {
          short *num = va_arg(*list, short *);
          *num = (short)n * (short)spec->sign;
        } else if (spec->l) {
          long *num = va_arg(*list, long *);
          *num = n * (long)spec->sign;
        } else {
          int *num = va_arg(*list, int *);
          *num = (int)n * (int)spec->sign;
        }
      } else  // o, u, x
      {
        if (spec->h) {
          unsigned short *num = va_arg(*list, unsigned short *);
          *num = (unsigned short)n;
        } else if (spec->l) {
          unsigned long *num = va_arg(*list, unsigned long *);
          *num = (unsigned long)n;
        } else {
          unsigned int *num = va_arg(*list, unsigned int *);
          *num = (unsigned int)n;
        }
      }
      all->success += 1;
    }
    spec->keep_going = 0;
  }
}
void proceed_f(char **str, specif *spec, va_list *list, common *all) {
  set_width(str, spec);
  long double ld = strtold_ptr(str, spec, all);
  if (**str && lib_strchr("eE", **str) && all->flag) {
    (*str)++;
    ld *= expo(str, spec);
  }
  assume_fl(ld, spec, list, all);
}

long double strtold_ptr(char **str, specif *spec, common *all) {
  long double result = 0;
  while (**str == ' ') (*str)++;
  spec->sign = 1;
  if ((**str == '-' || **str == '+') && spec->w) {
    spec->sign = (**str == '-') ? -1 : 1;
    (*str)++;
    spec->w--;
  }
  if (!(lib_is_digit(**str) || **str == '.')) all->flag = 0;
  while (**str && lib_is_digit(**str) && spec->w) {
    result = result * (long double)10.0 + (**str - '0');
    (*str)++;
    spec->w--;
  }
  if (**str == '.' && spec->w) {
    (*str)++;
    spec->w--;
    long double tmp = (long double)0.1;
    while (**str && lib_is_digit(**str) && spec->w) {
      result += (long double)(**str - '0') * tmp;
      (*str)++;
      tmp /= 10;
      spec->w--;
    }
  }
  return result;
}

void assume_fl(long double ld, specif *spec, va_list *list, common *all) {
  if (all->flag) {
    if (!(spec->star)) {
      if (spec->L) {
        long double *value = va_arg(*list, long double *);
        *value = ld * (long double)spec->sign;
      } else if (spec->l) {
        double *value = va_arg(*list, double *);
        *value = (double)ld * (double)spec->sign;
      } else {
        float *value = va_arg(*list, float *);
        *value = (float)ld * (float)spec->sign;
      }
      all->success += 1;
    }
    spec->keep_going = 0;
  }
}

void proceed_c(char **str, specif *spec, va_list *list, common *all) {
  while (is_blank(**str)) (*str)++;
  if ((int)**str < 0 && spec->l) all->flag = 0;
  if (**str && all->flag) {
    if (spec->l) {
      int *num = va_arg(*list, int *);
      *num = (int)**str;
    } else {
      char *num = va_arg(*list, char *);
      *num = (char)**str;
    }
    (*str)++;
    all->success += 1;
  } else
    all->flag = 0;
  spec->keep_going = 0;
}

long long is_blank(char c) { return (c == ' ' || c == '\n' || c == '\t'); }

long long is_oct(char c) { return c >= '0' && c < '8'; }

long long is_hex(char c) {
  return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') ||
         (c >= 'A' && c <= 'F');
}

void extra(const char *ptr, specif *spec) {
  if (*ptr == 'h')
    spec->h = 1;
  else if (*ptr == 'l')
    spec->l = 1;
  else if (*ptr == 'L')
    spec->L = 1;
  else if (*ptr == '*')
    spec->star = 1;
  else if (lib_is_digit(*ptr)) {
    char tmp[2] = {0};
    tmp[0] = *ptr;
    lib_strcat(spec->width, tmp);
  }
}

long double expo(char **str, specif *spec) {
  char sign = 0;
  if (spec->w) {
    if ((**str == '-' || **str == '+')) {
      sign = (**str == '-') ? 1 : 0;
      (*str)++;
      spec->w--;
    }
  }
  return power_10(str, spec, sign);
}

long double power_10(char **str, specif *spec, char sign) {
  long double result = (long double)1.0;
  long long pow = str_to_int_ptr(str, spec);
  while (pow) {
    result *= (long double)10.0;
    pow--;
  }
  return (sign) ? (long double)1 / result : result;
}

long long str_to_int_ptr(char **str, specif *spec) {
  long long result = 0;
  while (lib_is_digit(**str) && spec->w) {
    result = result * 10 + (**str - '0');
    (*str)++;
    spec->w--;
  }
  return result;
}

void set_width(char **str, specif *spec) {
  spec->w = lib_strtoi(spec->width);
  if (spec->w == 0) spec->w = lib_SIZE_MAX;
  while (is_blank(**str)) (*str)++;
}

void fill_ints(const char *ptr, specif *spec) {
  if (*ptr == 'i') {
    spec->i = 1;
    spec->base = 8;
  } else if (*ptr == 'o') {
    spec->o = 1;
    spec->base = 8;
  } else if (*ptr == 'd') {
    spec->d = 1;
    spec->base = 10;
  } else if (*ptr == 'p') {
    spec->p = 1;
    spec->base = 10;
  } else if (*ptr == 'u') {
    spec->u = 1;
    spec->base = 10;
  } else if (*ptr == 'x' || *ptr == 'X') {
    spec->x = 1;
    spec->base = 16;
  }
}

long long hexing(char **str, specif *spec, const common *all) {
  long long n = 0;
  while (**str && is_hex(**str) && spec->e < spec->w && all->flag) {
    if (**str <= '9')
      n = n * spec->base + (**str - '0');
    else if (**str <= 'F')
      n = n * spec->base + (**str - 'A' + 10);
    else
      n = n * spec->base + (**str - 'a' + 10);
    (*str)++;
    spec->e++;
  }
  return n;
}
