#include <check.h>
#include <string.h>

#include "../lib_string.h"

// Тест: строки идентичны
START_TEST(test_strncmp_equal_strings) {
  const char str1[] = "Hello, world!";
  const char str2[] = "Hello, world!";
  size_t n = 6;

  int result = lib_strncmp(str1, str2, n);
  ck_assert_int_eq(result, strncmp(str1, str2, n));
}
END_TEST

// Тест: первая строка меньше, n больше длины строки
// START_TEST(test_strncmp_first_less) {
//   const char str1[] = "Hel";
//   const char str2[] = "Hello, world!";
//   size_t n = 6;

//   int result = lib_strncmp(str1, str2, n);
//   ck_assert_int_eq(result, strncmp(str1, str2, n));
// }
// END_TEST

// Тест: первая строка больше, n больше длины строки
// START_TEST(test_strncmp_first_greater) {
//   const char str1[] = "Hello, world!";
//   const char str2[] = "Hel";
//   size_t n = 1;

//   int result = lib_strncmp(str1, str2, n);
//   ck_assert_int_eq(result, strncmp(str1, str2, n));

//   n = 6;

//   result = lib_strncmp(str1, str2, n);
//   ck_assert_int_eq(result, strncmp(str1, str2, n));
// }
// END_TEST

// Тест: строки пустые, n не может быть больше длины строки
START_TEST(test_strncmp_empty_strings) {
  const char str1[] = "";
  const char str2[] = "";
  size_t n = 0;

  int result = lib_strncmp(str1, str2, n);
  ck_assert_int_eq(result, strncmp(str1, str2, n));
}
END_TEST

// Тест: длинные строки одинаковые
START_TEST(test_strncmp_long_equal_strings) {
  char str1[1000];
  char str2[1000];
  for (int i = 0; i < 999; i++) {
    str1[i] = str2[i] = 'a';
  }
  str1[999] = str2[999] = '\0';
  size_t n = 1;

  int result = lib_strncmp(str1, str2, n);
  ck_assert_int_eq(result, strncmp(str1, str2, n));

  n = 500;

  result = lib_strncmp(str1, str2, n);
  ck_assert_int_eq(result, strncmp(str1, str2, n));

  n = 1000;

  result = lib_strncmp(str1, str2, n);
  ck_assert_int_eq(result, strncmp(str1, str2, n));
}
END_TEST

// Тест: длинные строки, первая больше
START_TEST(test_strncmp_long_first_greater) {
  char str1[1000];
  char str2[1000];
  for (int i = 0; i < 998; i++) {
    str1[i] = str2[i] = 'a';
  }
  str1[998] = 'b';
  str2[998] = 'a';
  str1[999] = str2[999] = '\0';
  size_t n = 500;

  int result = lib_strncmp(str1, str2, n);
  ck_assert_int_eq(result, strncmp(str1, str2, n));

  n = 1000;

  result = lib_strncmp(str1, str2, n);
  ck_assert_int_eq(result, strncmp(str1, str2, n));
}
END_TEST

// Тест: длинные строки , вторая больше
START_TEST(test_strncmp_long_second_greater) {
  char str1[1000];
  char str2[1000];
  for (int i = 0; i < 998; i++) {
    str1[i] = str2[i] = 'a';
  }
  str1[998] = 'a';
  str2[998] = 'b';
  str1[999] = str2[999] = '\0';
  size_t n = 991;

  int result = lib_strncmp(str1, str2, n);
  ck_assert_int_eq(result, strncmp(str1, str2, n));

  n = 1000;

  result = lib_strncmp(str1, str2, n);
  ck_assert_int_eq(result, strncmp(str1, str2, n));
}
END_TEST

// Тест: строки с символами из ASCII
START_TEST(test_strncmp_ascii_diff) {
  const char str1[] = "abc\x7Fqwerty";
  const char str2[] = "abc\x80qwerty";
  size_t n = 5;

  int result = lib_strncmp(str1, str2, n);
  ck_assert_int_eq(result, strncmp(str1, str2, n));
}
END_TEST

// Тест: строки с символами нулевого байта
START_TEST(test_strncmp_with_null_byte) {
  const char str1[] = "abc\0def";
  const char str2[] = "abc\0xyz";
  size_t n = 5;

  int result = lib_strncmp(str1, str2, n);
  ck_assert_int_eq(result, strncmp(str1, str2, n));
}
END_TEST

Suite *strncmp_suite(void) {
  Suite *s = suite_create("lib_strncmp Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_strncmp_equal_strings);
  tcase_add_test(tc_core, test_strncmp_empty_strings);
  tcase_add_test(tc_core, test_strncmp_long_equal_strings);
  tcase_add_test(tc_core, test_strncmp_long_first_greater);
  tcase_add_test(tc_core, test_strncmp_long_second_greater);
  tcase_add_test(tc_core, test_strncmp_ascii_diff);
  tcase_add_test(tc_core, test_strncmp_with_null_byte);

  suite_add_tcase(s, tc_core);
  return s;
}
