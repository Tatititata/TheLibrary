#include <check.h>

#include "../lib_sscanf.h"

// Тест стандартного числа
START_TEST(test_standard_case) {
  const char input[] = "42   abc f1      18";
  const char format[] = "%d abc d %d %d";

  int value1 = 0, value2 = 0;
  int lib_value1 = 0, lib_value2 = 0;

  int std_result = sscanf(input, format, &value1, &value2, &value2);
  int lib_result =
      lib_sscanf(input, format, &lib_value1, &lib_value2, &lib_value2);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(value1, lib_value1);
  ck_assert_int_eq(value2, lib_value2);
}
END_TEST

// Тест стандартного числа
START_TEST(test_NULL) {
  const char input[] = "";
  const char format[] = "%d abc d %d %d";

  int value1 = 0, value2 = 0;
  int lib_value1 = 0, lib_value2 = 0;

  int std_result = sscanf(input, format, &value1, &value2, &value2);
  int lib_result =
      lib_sscanf(input, format, &lib_value1, &lib_value2, &lib_value2);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(value1, lib_value1);
  ck_assert_int_eq(value2, lib_value2);
}
END_TEST

// Тест неправильного формата
START_TEST(test_invalid_format) {
  const char input[] = "abc1d 123";
  const char format[] = "%d %d";
  int value1 = 0, value2 = 0;

  int std_result = sscanf(input, format, &value1, &value1);
  int lib_result = lib_sscanf(input, format, &value2, &value2);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(value1, value2);
}
END_TEST

// Тест пробелов перед числом
START_TEST(test_leading_spaces) {
  const char input[] = "   123 456";
  const char format[] = "%d %d";
  int value1 = 0, value2 = 0;

  int std_result = sscanf(input, format, &value1, &value1);
  int lib_result = lib_sscanf(input, format, &value2, &value2);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(value1, value2);
}
END_TEST

// Тест нескольких аргументов
START_TEST(test_multiple_arguments) {
  const char input[] = "42 hello 3.14 hello";
  const char format[] = "%d %s %f %*s %s";

  int int_val1 = 0, int_val2 = 0;
  float float_val1 = 0, float_val2 = 0;
  char str_val1[10] = {0}, str_val2[10] = {0};

  int std_result =
      sscanf(input, format, &int_val1, str_val1, &float_val1, str_val1);
  int lib_result =
      lib_sscanf(input, format, &int_val2, str_val2, &float_val2, str_val2);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(int_val1, int_val2);
  ck_assert_float_eq(float_val1, float_val2);
  ck_assert_str_eq(str_val1, str_val2);
}
END_TEST

// Тест недостающих аргументов
START_TEST(test_missing_arguments) {
  const char input[] = "42";
  const char format[] = "%d %f %f";
  int int_val_std = 0, int_val_s21 = 0;
  float float_val_std = 0, float_val_s21 = 0;

  int std_result =
      sscanf(input, format, &int_val_std, &float_val_std, &float_val_std);
  int lib_result =
      lib_sscanf(input, format, &int_val_s21, &float_val_s21, &float_val_s21);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(int_val_std, int_val_s21);
  ck_assert_float_eq(float_val_std, float_val_s21);
}
END_TEST

// Тест нулевой строки
START_TEST(test_null_string) {
  const char *input = "";
  const char format[] = "123";

  int std_result = sscanf(input, format);
  int lib_result = lib_sscanf(input, format);

  ck_assert_int_eq(lib_result, std_result);
}
END_TEST

// Тест обработки символа '%'
START_TEST(test_percent_character) {
  const char input[] = "42% 1213%";
  const char format[] = "%d%% %d%%";
  int std_value = 0, lib_value = 0;

  int std_result = sscanf(input, format, &std_value, &std_value);
  int lib_result = lib_sscanf(input, format, &lib_value, &lib_value);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_value, lib_value);
}
END_TEST

// Тест ограничения ширины
START_TEST(test_width_limit) {
  const char input[] = "12345";
  const char format[] = "%3d%3d";
  int std_value = 0, lib_value = 0;

  int std_result = sscanf(input, format, &std_value, &std_value);
  int lib_result = lib_sscanf(input, format, &lib_value, &lib_value);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_value, lib_value);
}
END_TEST

// Тест спецификатора %c
START_TEST(test_specifier_c) {
  const char input[] = "A";
  const char format[] = "%c%c";

  char std_value = 0, lib_value = 0;

  int std_result = sscanf(input, format, &std_value, &std_value);
  int lib_result = lib_sscanf(input, format, &lib_value, &lib_value);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_value, lib_value);
}
END_TEST

// Тест спецификатора %d
START_TEST(test_specifier_d) {
  const char input[] = "42";
  const char format[] = "%d";
  int std_value = 0, lib_value = 0;

  int std_result = sscanf(input, format, &std_value);
  int lib_result = lib_sscanf(input, format, &lib_value);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_value, lib_value);
}
END_TEST

// Тест спецификатора %i
START_TEST(test_specifier_i) {
  const char input[] = "042 0123";
  const char format[] = "%i %i";
  int std_value = 0, lib_value = 0;

  int std_result = sscanf(input, format, &std_value, &std_value);
  int lib_result = lib_sscanf(input, format, &lib_value, &lib_value);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_value, lib_value);
}
END_TEST

// Тест спецификатора %o
START_TEST(test_specifier_o) {
  const char input[] = "52 555 999";
  const char format[] = "%o %ho %o %ho";
  unsigned int std_value = 0, lib_value = 0;
  unsigned short std_short = 0, lib_short = 0;

  int std_result =
      sscanf(input, format, &std_value, &std_short, &std_value, &std_short);
  int lib_result =
      lib_sscanf(input, format, &lib_value, &lib_short, &lib_value, &lib_short);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_value, lib_value);
  ck_assert_int_eq(std_short, lib_short);
}
END_TEST

// Тест спецификатора %u
START_TEST(test_specifier_u) {
  const char input[] = "4294967295 4564564";
  const char format[] = "%u %u";
  unsigned int std_value = 0, lib_value = 0;

  int std_result = sscanf(input, format, &std_value, &std_value);
  int lib_result = lib_sscanf(input, format, &lib_value, &lib_value);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_value, lib_value);
}
END_TEST

// Тест спецификатора %x и %X
START_TEST(test_specifier_xX) {
  const char input[] = "2A ff";
  const char format[] = "%x %x";
  unsigned int std_value = 0, lib_value = 0;

  int std_result = sscanf(input, format, &std_value, &std_value);
  int lib_result = lib_sscanf(input, format, &lib_value, &lib_value);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_value, lib_value);
}
END_TEST

// Тест длины h
START_TEST(test_length_h) {
  const char input[] = "32767 654";
  const char format[] = "%hd %hd";
  short std_value = 0, lib_value = 0;

  int std_result = sscanf(input, format, &std_value, &std_value);
  int lib_result = lib_sscanf(input, format, &lib_value, &lib_value);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_value, lib_value);
}
END_TEST

// Тест длины L
START_TEST(test_length_L) {
  const char input[] = "3.141592653589793";
  const char format[] = "%Lf";
  long double std_value = 0, lib_value = 0;

  int std_result = sscanf(input, format, &std_value);
  int lib_result = lib_sscanf(input, format, &lib_value);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_ldouble_eq(fabsl(std_value - lib_value) < 1e-9, 1);

  // ck_assert_ldouble_eq(std_value, lib_value);
}
END_TEST

// Тест спецификатора %lc для широких символов
START_TEST(test_specifier_lc) {
  const char input[] = "жЯё";
  const char format[] = "%lc%c";
  int std_value = 0, lib_value = 0;
  char std_char = 0, lib_char = 0;

  int std_result = sscanf(input, format, &std_value, &std_char);
  int lib_result = lib_sscanf(input, format, &lib_value, &lib_char);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_value, lib_value);
  ck_assert_int_eq(std_char, lib_char);
}
END_TEST

// Тест спецификатора %lc для широких символов
START_TEST(test_specifier_lc_01) {
  const char input[] = "жЯё";

  const char format[] = "%c%c";
  char std_char1 = 0, std_char2 = 0;
  char lib_char1 = 0, lib_char2 = 0;
  int std_result1 = sscanf(input, format, &std_char1, &std_char2);
  int lib_result1 = lib_sscanf(input, format, &lib_char1, &lib_char2);

  ck_assert_int_eq(lib_result1, std_result1);
  ck_assert_int_eq(std_char1, lib_char1);
  ck_assert_int_eq(std_char2, lib_char2);
}
END_TEST

// Тест спецификатора %lc для широких символов
START_TEST(test_specifier_lc_02) {
  const char input[] = "qwerty";
  const char format[] = "%lc%c";
  int std_value = 0, lib_value = 0;
  char std_char = 0, lib_char = 0;
  int std_result = sscanf(input, format, &std_value, &std_char);
  int lib_result = lib_sscanf(input, format, &lib_value, &lib_char);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_value, lib_value);
  ck_assert_int_eq(std_char, lib_char);
}
END_TEST

// Тест спецификатора %lc для широких символов
START_TEST(test_specifier_lc_03) {
  const char input[] = "qwerty";
  const char format[] = "%c%c";
  char std_value = 0, lib_value = 0;
  char std_char = 0, lib_char = 0;

  int std_result = sscanf(input, format, &std_char, &std_value);
  int lib_result = lib_sscanf(input, format, &lib_char, &lib_value);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_char, lib_char);
  ck_assert_int_eq(std_value, lib_value);
}
END_TEST

// Тест спецификатора %c с пробелами
START_TEST(test_specifier_c_with_spaces) {
  const char input[] = " A";

  const char format[] = " %c";
  char std_char = 0, lib_char = 0;

  int std_result = sscanf(input, format, &std_char);
  int lib_result = lib_sscanf(input, format, &lib_char);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_char, lib_char);
}
END_TEST

// Тест сочетания разных спецификаторов
START_TEST(test_combined_specifiers) {
  const char input[] = "42 0x2A 075 4294967295 A";
  const char format[] = "%d %x %o %u %c";
  int std_int_val = 0;
  unsigned int std_hex_val = 0, std_oct_val = 0, std_uint_val = 0;
  char std_char_val = 0;
  int lib_int_val = 0;
  unsigned int lib_hex_val = 0, lib_oct_val = 0, lib_uint_val = 0;
  char lib_char_val = 0;

  int std_result = sscanf(input, format, &std_int_val, &std_hex_val,
                          &std_oct_val, &std_uint_val, &std_char_val);
  int lib_result = lib_sscanf(input, format, &lib_int_val, &lib_hex_val,
                              &lib_oct_val, &lib_uint_val, &lib_char_val);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_int_val, lib_int_val);
  ck_assert_int_eq(std_hex_val, lib_hex_val);  // 0x2A
  ck_assert_int_eq(std_oct_val, lib_oct_val);  // 075
  ck_assert_int_eq(std_uint_val, lib_uint_val);
  ck_assert_int_eq(std_char_val, lib_char_val);
}
END_TEST

// Тест обработки дополнительного текста в строке
START_TEST(test_specifiers_with_text) {
  const char input[] = "test-908 cb -599999abcfffff 0001";
  void *p1 = NULL, *p2 = NULL, *p3 = NULL, *p4 = NULL, *p5 = NULL;

  int std_result = sscanf(input, "test%p %p %p %p %p", &p1, &p2, &p3, &p4, &p5);
  int lib_result =
      lib_sscanf(input, "test%p %p %p %p %p", &p1, &p2, &p3, &p4, &p5);

  ck_assert_int_eq(lib_result, std_result);
}
END_TEST

// Тест сочетания числовых спецификаторов и строки
START_TEST(test_combined_numeric_and_string) {
  const char input[] = "42 0x2A 075 string str";

  const char format[] = "%d %x %o %s %s";
  int std_int_val = 0;
  unsigned int std_hex_val = 0, std_oct_val = 0;
  char std_str_val[20] = {0};
  int lib_int_val = 0;
  unsigned int lib_hex_val = 0, lib_oct_val = 0;
  char lib_str_val[20] = {0};

  int std_result = sscanf(input, format, &std_int_val, &std_hex_val,
                          &std_oct_val, std_str_val, std_str_val);
  int lib_result = lib_sscanf(input, format, &lib_int_val, &lib_hex_val,
                              &lib_oct_val, lib_str_val, lib_str_val);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_int_val, lib_int_val);
  ck_assert_int_eq(std_hex_val, lib_hex_val);  // 0x2A
  ck_assert_int_eq(std_oct_val, lib_oct_val);  // 075
  ck_assert_str_eq(std_str_val, lib_str_val);
}
END_TEST

// Тест сочетания символов, чисел и текста
START_TEST(test_combined_char_numeric_text) {
  const char input[] = "C 12345 test-text ";
  const char format[] = "%c %d %s";

  char std_char_val = 0;
  int std_int_val = 0;
  char std_str_val[20] = {0};

  char lib_char_val = 0;
  int lib_int_val = 0;
  char lib_str_val[20] = {0};

  int std_result =
      sscanf(input, format, &std_char_val, &std_int_val, std_str_val);
  int lib_result =
      lib_sscanf(input, format, &lib_char_val, &lib_int_val, lib_str_val);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_char_val, lib_char_val);
  ck_assert_int_eq(std_int_val, lib_int_val);
  ck_assert_str_eq(std_str_val, lib_str_val);
}
END_TEST

// Тест сочетания указателей и чисел
START_TEST(test_combined_pointers_and_numbers) {
  const char input[] = "0x7ffeeffffffffffffffffffff 42";
  const char format[] = "%p %d";

  void *std_ptr = NULL, *lib_ptr = NULL;
  ;
  int std_value = 0, lib_value = 0;

  int std_result = sscanf(input, format, &std_ptr, &std_value);
  int lib_result = lib_sscanf(input, format, &lib_ptr, &lib_value);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_value, lib_value);
  ck_assert_ptr_eq(std_ptr, lib_ptr);
}
END_TEST

// Тест вещественных чисел
START_TEST(test_real_numbers_sscanf) {
  const char input[] =
      "0.123 test 0.456 real0.999999999999 0.00000000001 numbers "
      "99999999999999999";
  const char format[] = "%e test %g real %f %E numbers %G";

  float std_fl_1 = 0, std_fl_2 = 0, std_fl_3 = 0, std_fl_4 = 0, std_fl_5 = 0;
  float lib_fl_1 = 0, lib_fl_2 = 0, lib_fl_3 = 0, lib_fl_4 = 0, lib_fl_5 = 0;
  int std_result = sscanf(input, format, &std_fl_1, &std_fl_2, &std_fl_3,
                          &std_fl_4, &std_fl_5);
  int lib_result = lib_sscanf(input, format, &lib_fl_1, &lib_fl_2, &lib_fl_3,
                              &lib_fl_4, &lib_fl_5);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_fl_1 == lib_fl_1, 1);
  ck_assert_int_eq(std_fl_2 == lib_fl_2, 1);
  ck_assert_int_eq(std_fl_3 == lib_fl_3, 1);
  ck_assert_int_eq(std_fl_4 == lib_fl_4, 1);
  ck_assert_int_eq(std_fl_5 == lib_fl_5, 1);
}
END_TEST

// Тест вещественных чисел экспонента
START_TEST(test_real_numbers_expo) {
  const char input[] =
      "0.123e12 test -.456E-6 real+999999999999.0e-8 0.00000000001 numbers "
      "+0.000001e-5";
  const char format[] = "%e test %g real %f %E numbers %G";

  float std_fl_1 = 0, std_fl_2 = 0, std_fl_3 = 0, std_fl_4 = 0, std_fl_5 = 0;
  float lib_fl_1 = 0, lib_fl_2 = 0, lib_fl_3 = 0, lib_fl_4 = 0, lib_fl_5 = 0;
  int std_result = sscanf(input, format, &std_fl_1, &std_fl_2, &std_fl_3,
                          &std_fl_4, &std_fl_5);
  int lib_result = lib_sscanf(input, format, &lib_fl_1, &lib_fl_2, &lib_fl_3,
                              &lib_fl_4, &lib_fl_5);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_fl_1 == lib_fl_1, 1);
  ck_assert_int_eq(std_fl_2 == lib_fl_2, 1);
  ck_assert_int_eq(std_fl_3 == lib_fl_3, 1);
  ck_assert_int_eq(std_fl_4 == lib_fl_4, 1);
  ck_assert_int_eq(std_fl_5 == lib_fl_5, 1);
}
END_TEST

// Тест n
START_TEST(test_n) {
  const char input[] = "software is like sex: it's better when it's free";
  const char format[] =
      "software is l%nike sex: it'%ns better when it's free%n";
  int n1_std = 0, n2_std = 0, n3_std = 0;
  int n1_s21 = 0, n2_s21 = 0, n3_s21 = 0;

  int std_result = sscanf(input, format, &n1_std, &n2_std, &n3_std);
  int lib_result = lib_sscanf(input, format, &n1_s21, &n2_s21, &n3_s21);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(n1_std, n1_s21);
  ck_assert_int_eq(n2_std, n2_s21);
  ck_assert_int_eq(n3_std, n3_s21);
}
END_TEST

// Тест звезд
START_TEST(test_stars) {
  const char input[] =
      "0.123e12 test -.456E-6 real+999999999999.0e-8 0.00000000001 numbers "
      "+0.000001e-5";
  const char format[] = "%*e test %*g real %*f %E numbers %*G";

  float std_fl_1 = 0, std_fl_2 = 0, std_fl_3 = 0, std_fl_4 = 0, std_fl_5 = 0;
  float lib_fl_1 = 0, lib_fl_2 = 0, lib_fl_3 = 0, lib_fl_4 = 0, lib_fl_5 = 0;

  int std_result = sscanf(input, format, &std_fl_1);
  int lib_result = lib_sscanf(input, format, &lib_fl_1);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_fl_1 == lib_fl_1, 1);
  ck_assert_int_eq(std_fl_2 == lib_fl_2, 1);
  ck_assert_int_eq(std_fl_3 == lib_fl_3, 1);
  ck_assert_int_eq(std_fl_4 == lib_fl_4, 1);
  ck_assert_int_eq(std_fl_5 == lib_fl_5, 1);
}
END_TEST

// Тест нескольких аргументов
START_TEST(test_width_for_all_01) {
  const char input[] = "123456789123456789123456789123456789123456789";
  const char format[] = "%2d %3i %4e %5lE %6lf        ";

  float std_fl_1 = 0;
  double std_dou_1 = 0, std_dou_2 = 0;
  int std_int_1 = 0, std_int_2 = 0;
  float lib_fl_1 = 0;
  double lib_dou_1 = 0, lib_dou_2 = 0;
  int lib_int_1 = 0, lib_int_2 = 0;

  int std_result = sscanf(input, format, &std_int_1, &std_int_2, &std_fl_1,
                          &std_dou_1, &std_dou_2);
  int lib_result = lib_sscanf(input, format, &lib_int_1, &lib_int_2, &lib_fl_1,
                              &lib_dou_1, &lib_dou_2);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_int_1, lib_int_1);
  ck_assert_int_eq(std_int_2, lib_int_2);
  ck_assert_float_eq(std_fl_1 - lib_fl_1 < 1e-9, 1);
  ck_assert_float_eq(std_dou_1 - lib_dou_1 < 1e-9, 1);
  ck_assert_float_eq(std_dou_2 - lib_dou_2 < 1e-9, 1);
}
END_TEST

// Тест нескольких аргументов
START_TEST(test_width_for_all_02) {
  const char input[] = "123456789123456789123456789123456789123456789";
  const char format[] = "%7Lg %8LG %9u %10o %11x %12lX %9s";

  long double std_ld_1 = 0, std_ld_2 = 0;
  unsigned int std_int_1 = 0, std_int_2 = 0;
  unsigned int std_uint_1 = 0;
  long unsigned std_uint_2 = 0;

  long double lib_ld_1 = 0, lib_ld_2 = 0;
  unsigned int lib_int_1 = 0, lib_int_2 = 0;
  unsigned int lib_uint_1 = 0;
  long unsigned lib_uint_2 = 0;

  char std_val[10] = {0}, lib_val[10] = {0};
  int std_result = sscanf(input, format, &std_ld_1, &std_ld_2, &std_int_1,
                          &std_int_2, &std_uint_1, &std_uint_2, std_val);
  int lib_result = lib_sscanf(input, format, &lib_ld_1, &lib_ld_2, &lib_int_1,
                              &lib_int_2, &lib_uint_1, &lib_uint_2, lib_val);

  ck_assert_int_eq(lib_result, std_result);
  ck_assert_int_eq(std_int_1, lib_int_1);
  ck_assert_int_eq(std_int_2, lib_int_2);
  ck_assert_float_eq(std_ld_1 - lib_ld_1 < 1e-9, 1);
  ck_assert_float_eq(std_ld_2 - lib_ld_2 < 1e-9, 1);
  ck_assert_int_eq(std_uint_1, lib_uint_1);
  ck_assert_int_eq(std_uint_2, lib_uint_2);
  ck_assert_str_eq(std_val, lib_val);
}
END_TEST

Suite *sscanf_suite(void) {
  Suite *s = suite_create("Sscanf Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_NULL);
  tcase_add_test(tc_core, test_standard_case);
  tcase_add_test(tc_core, test_width_for_all_01);
  tcase_add_test(tc_core, test_width_for_all_02);
  tcase_add_test(tc_core, test_stars);
  tcase_add_test(tc_core, test_n);
  tcase_add_test(tc_core, test_real_numbers_expo);
  tcase_add_test(tc_core, test_real_numbers_sscanf);
  tcase_add_test(tc_core, test_invalid_format);
  tcase_add_test(tc_core, test_leading_spaces);
  tcase_add_test(tc_core, test_multiple_arguments);
  tcase_add_test(tc_core, test_missing_arguments);
  tcase_add_test(tc_core, test_null_string);
  tcase_add_test(tc_core, test_percent_character);
  tcase_add_test(tc_core, test_width_limit);
  tcase_add_test(tc_core, test_specifier_c);
  tcase_add_test(tc_core, test_specifier_d);
  tcase_add_test(tc_core, test_specifier_i);
  tcase_add_test(tc_core, test_specifier_o);
  tcase_add_test(tc_core, test_specifier_u);
  tcase_add_test(tc_core, test_specifier_xX);
  tcase_add_test(tc_core, test_length_h);
  tcase_add_test(tc_core, test_length_L);
  tcase_add_test(tc_core, test_combined_specifiers);
  tcase_add_test(tc_core, test_specifiers_with_text);
  tcase_add_test(tc_core, test_combined_numeric_and_string);
  tcase_add_test(tc_core, test_combined_char_numeric_text);
  tcase_add_test(tc_core, test_combined_pointers_and_numbers);
  tcase_add_test(tc_core, test_specifier_lc);
  tcase_add_test(tc_core, test_specifier_lc_01);
  tcase_add_test(tc_core, test_specifier_lc_02);
  tcase_add_test(tc_core, test_specifier_lc_03);
  tcase_add_test(tc_core, test_specifier_c_with_spaces);

  suite_add_tcase(s, tc_core);
  return s;
}
