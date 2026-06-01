#include <check.h>
#include <string.h>

#include "../lib_string.h"

// Тест: копирование строки длиной меньше n
START_TEST(test_strncpy_partial_copy) {
  const char src[] = "Hello";
  char dest[20] = {0};
  lib_size_t n = 10;

  lib_strncpy(dest, src, n);
  ck_assert_str_eq(dest, "Hello");
}
END_TEST

// Тест: копирование строки длиной равной n
START_TEST(test_strncpy_exact_length) {
  const char src[] = "Hello";
  char dest[20] = {0};
  lib_size_t n = 5;

  lib_strncpy(dest, src, n);
  ck_assert_str_eq(dest, "Hello");
}
END_TEST

// Тест: копирование строки длиной больше n
START_TEST(test_strncpy_truncated) {
  const char src[] = "Hello, world!";
  char dest[20] = {0};
  lib_size_t n = 5;

  lib_strncpy(dest, src, n);
  ck_assert_mem_eq(dest, "Hello", n);
  ck_assert(dest[n] == '\0');
}
END_TEST

// Тест: копирование пустой строки
START_TEST(test_strncpy_empty_source) {
  const char src[] = "";
  char dest[20] = {0};
  lib_size_t n = 5;

  lib_strncpy(dest, src, n);
  ck_assert_str_eq(dest, "");
}
END_TEST

// Тест: копирование строки с n = 0
START_TEST(test_strncpy_zero_n) {
  const char src[] = "Hello";
  char dest[20] = "Initial";
  lib_size_t n = 0;

  lib_strncpy(dest, src, n);
  ck_assert_str_eq(dest, "Initial");
}
END_TEST

// Тест: длинный исходный массив
START_TEST(test_strncpy_long_source) {
  char src[100] = {0};
  char dest[150] = {0};
  for (int i = 0; i < 99; i++) src[i] = 'a';
  src[99] = '\0';
  lib_size_t n = 50;

  lib_strncpy(dest, src, n);
  ck_assert_mem_eq(dest, src, n);
}
END_TEST

// Тест: строка длиной меньше n, добавляются нулевые байты
START_TEST(test_strncpy_padding_null_bytes) {
  const char src[] = "Short";
  char dest[10] = {0};
  lib_size_t n = 8;

  lib_strncpy(dest, src, n);
  ck_assert_mem_eq(dest, "Short\0\0\0", n);
}
END_TEST

// Тест: строка src содержит символы \0 внутри
START_TEST(test_strncpy_internal_nulls) {
  char dest[10] = "Data";
  const char *src = "Test";
  lib_size_t n = 8;

  lib_strncpy(dest, src, n);

  char expected[10] = {'T', 'e', 's', 't', '\0', '\0', '\0', '\0', '\0', '\0'};

  ck_assert_mem_eq(dest, expected, 8);
}
END_TEST

// Тест: строка src пуста, проверяем нулевые байты
START_TEST(test_strncpy_empty_source_with_n) {
  const char src[] = "";
  char dest[10] = {0};
  lib_size_t n = 5;

  lib_strncpy(dest, src, n);
  ck_assert_mem_eq(dest, "\0\0\0\0\0", n);
}
END_TEST

// Тест: строка dest содержит данные до копирования
START_TEST(test_strncpy_overwrite_dest) {
  const char src[] = "Replace";
  char dest[20] = "ExistingData";
  lib_size_t n = 7;

  lib_strncpy(dest, src, n);
  ck_assert_mem_eq(dest, "Replace", n);
}
END_TEST

// Тест: n превышает длину src
START_TEST(test_strncpy_large_n) {
  const char src[] = "Small";
  char dest[100] = {0};
  lib_size_t n = 50;

  lib_strncpy(dest, src, n);
  ck_assert_str_eq(dest, "Small");
  for (lib_size_t i = strlen(src); i < n; i++) {
    ck_assert(dest[i] == '\0');
  }
}
END_TEST

Suite *strncpy_suite(void) {
  Suite *s = suite_create("lib_strncpy Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_strncpy_partial_copy);
  tcase_add_test(tc_core, test_strncpy_exact_length);
  tcase_add_test(tc_core, test_strncpy_truncated);
  tcase_add_test(tc_core, test_strncpy_empty_source);
  tcase_add_test(tc_core, test_strncpy_zero_n);
  tcase_add_test(tc_core, test_strncpy_long_source);
  tcase_add_test(tc_core, test_strncpy_padding_null_bytes);
  tcase_add_test(tc_core, test_strncpy_internal_nulls);
  tcase_add_test(tc_core, test_strncpy_empty_source_with_n);
  tcase_add_test(tc_core, test_strncpy_overwrite_dest);

  tcase_add_test(tc_core, test_strncpy_large_n);

  suite_add_tcase(s, tc_core);
  return s;
}
