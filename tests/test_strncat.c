#include <check.h>
#include <string.h>

#include "../lib_string.h"

// Тест: добавление строки с длиной меньше n
START_TEST(test_strncat_partial_copy) {
  char dest[20] = "Hello";
  const char src[] = " world!";
  lib_size_t n = 5;

  lib_strncat(dest, src, n);
  ck_assert_str_eq(dest, "Hello worl");
}
END_TEST

// Тест: добавление строки длиной равной n
START_TEST(test_strncat_exact_length) {
  char dest[20] = "Good";
  const char src[] = " morning";
  lib_size_t n = 8;

  lib_strncat(dest, src, n);
  ck_assert_str_eq(dest, "Good morning");
}
END_TEST

// Тест: добавление всей строки, если n больше длины src
START_TEST(test_strncat_full_copy) {
  char dest[20] = "Happy";
  const char src[] = " days";
  lib_size_t n = 10;

  lib_strncat(dest, src, n);
  ck_assert_str_eq(dest, "Happy days");
}
END_TEST

// Тест: добавление пустой строки
START_TEST(test_strncat_empty_source) {
  char dest[20] = "Hello";
  const char src[] = "";
  lib_size_t n = 5;

  lib_strncat(dest, src, n);
  ck_assert_str_eq(dest, "Hello");
}
END_TEST

// Тест: добавление в пустую строку
START_TEST(test_strncat_empty_dest) {
  char dest[20] = "";
  const char src[] = "world";
  lib_size_t n = 3;

  lib_strncat(dest, src, n);
  ck_assert_str_eq(dest, "wor");
}
END_TEST

// Тест: n равен 0
START_TEST(test_strncat_zero_n) {
  char dest[20] = "Hello";
  const char src[] = " world";
  lib_size_t n = 0;

  lib_strncat(dest, src, n);
  ck_assert_str_eq(dest, "Hello");
}
END_TEST

// Тест: длинный исходный массив
START_TEST(test_strncat_long_source) {
  char dest[100] = "Start";
  char src[100];
  for (int i = 0; i < 99; i++) src[i] = 'a';
  src[99] = '\0';
  lib_size_t n = 50;

  lib_strncat(dest, src, n);
  ck_assert(dest[5 + 50] == '\0');
}
END_TEST

// Тест: добавление строки с символами '\0' внутри
START_TEST(test_strncat_with_internal_nulls) {
  char dest[20] = "Prefix";
  const char src[] = "A\0B\0C";
  lib_size_t n = 5;

  lib_strncat(dest, src, n);
  ck_assert_str_eq(dest, "PrefixA");
  ck_assert(dest[7] == '\0');
}
END_TEST

// Тест: добавление строки с n больше длины dest
START_TEST(test_strncat_large_n) {
  char dest[20] = "Test";
  const char src[] = "123456789";
  lib_size_t n = 15;

  lib_strncat(dest, src, n);
  ck_assert_str_eq(dest, "Test123456789");
}
END_TEST

// Тест: добавление строки из одного символа
START_TEST(test_strncat_single_char) {
  char dest[20] = "Start";
  const char src[] = "X";
  lib_size_t n = 1;

  lib_strncat(dest, src, n);
  ck_assert_str_eq(dest, "StartX");
}
END_TEST

// Тест: добавление строки в начало (dest пустой)
START_TEST(test_strncat_to_empty_dest) {
  char dest[20] = "";
  const char src[] = "Begin";
  lib_size_t n = 5;

  lib_strncat(dest, src, n);
  ck_assert_str_eq(dest, "Begin");
}
END_TEST

Suite *strncat_suite(void) {
  Suite *s = suite_create("lib_strncat Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_strncat_partial_copy);
  tcase_add_test(tc_core, test_strncat_exact_length);
  tcase_add_test(tc_core, test_strncat_full_copy);
  tcase_add_test(tc_core, test_strncat_empty_source);
  tcase_add_test(tc_core, test_strncat_empty_dest);
  tcase_add_test(tc_core, test_strncat_zero_n);
  tcase_add_test(tc_core, test_strncat_long_source);
  tcase_add_test(tc_core, test_strncat_with_internal_nulls);
  tcase_add_test(tc_core, test_strncat_large_n);
  tcase_add_test(tc_core, test_strncat_single_char);
  tcase_add_test(tc_core, test_strncat_to_empty_dest);

  suite_add_tcase(s, tc_core);
  return s;
}
