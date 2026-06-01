#include <check.h>
#include <string.h>

#include "../lib_string.h"

// Стандартный случай
START_TEST(test_standard_case) {
  const char str1[] = "Hello, world!";
  const char str2[] = "Hello, World!";
  size_t n = strlen(str1);

  int result_std = memcmp(str1, str2, n);
  int result_s21 = lib_memcmp(str1, str2, n);

  ck_assert_int_eq(result_s21, result_std);
}
END_TEST

// Полное совпадение строк
START_TEST(test_full_match) {
  const char str1[] = "Hello, world!";
  const char str2[] = "Hello, world!";
  size_t n = strlen(str1);

  int result_std = memcmp(str1, str2, n);
  int result_s21 = lib_memcmp(str1, str2, n);

  ck_assert_int_eq(result_s21, result_std);
}
END_TEST

// Различие в начале
START_TEST(test_difference_at_start) {
  const char str1[] = "hello, world!";
  const char str2[] = "Hello, world!";
  size_t n = strlen(str1);

  int result_std = memcmp(str1, str2, n);
  int result_s21 = lib_memcmp(str1, str2, n);

  ck_assert_int_eq(result_s21, result_std);
}
END_TEST

// Различие в середине
START_TEST(test_difference_in_middle) {
  const char str1[] = "Hello, world!";
  const char str2[] = "Hello, WOrld!";
  size_t n = strlen(str1);

  int result_std = memcmp(str1, str2, n);
  int result_s21 = lib_memcmp(str1, str2, n);

  ck_assert_int_eq(result_s21, result_std);
}
END_TEST

// Различие в конце
START_TEST(test_difference_at_end) {
  const char str1[] = "Hello, world";
  const char str2[] = "Hello, world!";
  size_t n = strlen(str2);

  int result_std = memcmp(str1, str2, n);
  int result_s21 = lib_memcmp(str1, str2, n);

  ck_assert_int_eq(result_s21, result_std);
}
END_TEST

// Пустые строки
START_TEST(test_empty_strings) {
  const char str1[] = "";
  const char str2[] = "";
  size_t n = 0;

  int result_std = memcmp(str1, str2, n);
  int result_s21 = lib_memcmp(str1, str2, n);

  ck_assert_int_eq(result_s21, result_std);
}
END_TEST

// Сравнение с нулевыми байтами
START_TEST(test_null_bytes) {
  const char str1[] = "abc\0def";
  const char str2[] = "abc\0xyz";
  size_t n = 7;

  int result_std = memcmp(str1, str2, n);
  int result_s21 = lib_memcmp(str1, str2, n);

  ck_assert_int_eq(result_s21, result_std);
}
END_TEST

// Различная длина сравнения
START_TEST(test_different_lengths) {
  const char str1[] = "Hello";
  const char str2[] = "Hello, world!";
  size_t n = 5;

  int result_std = memcmp(str1, str2, n);
  int result_s21 = lib_memcmp(str1, str2, n);

  ck_assert_int_eq(result_s21, result_std);
}
END_TEST

// Сравнение одинаковых массивов байтов
START_TEST(test_identical_byte_arrays) {
  const unsigned char arr1[] = {1, 2, 3, 4, 5};
  const unsigned char arr2[] = {1, 2, 3, 4, 5};
  size_t n = sizeof(arr1);

  int result_std = memcmp(arr1, arr2, n);
  int result_s21 = lib_memcmp(arr1, arr2, n);

  ck_assert_int_eq(result_s21, result_std);
}
END_TEST

// Различие в массиве байтов
START_TEST(test_byte_array_difference) {
  const unsigned char arr1[] = {1, 2, 3, 4, 5};
  const unsigned char arr2[] = {1, 2, 0, 4, 5};
  size_t n = sizeof(arr1);

  int result_std = memcmp(arr1, arr2, n);
  int result_s21 = lib_memcmp(arr1, arr2, n);

  ck_assert_int_eq(result_s21, result_std);
}
END_TEST

// Сравнение массивов с нулевым размером
START_TEST(test_zero_size) {
  const char str1[] = "abc";
  const char str2[] = "def";
  size_t n = 0;

  int result_std = memcmp(str1, str2, n);
  int result_s21 = lib_memcmp(str1, str2, n);

  ck_assert_int_eq(result_s21, result_std);
}
END_TEST

// Сравнение с большим количеством байтов, чем есть в массиве
START_TEST(test_out_of_bounds_memory) {
  const char str1[] = "abc";
  const char str2[] = "abc";
  size_t n = sizeof(str1);

  int result_std = memcmp(str1, str2, n);
  int result_s21 = lib_memcmp(str1, str2, n);

  ck_assert_int_eq(result_s21, result_std);
}
END_TEST

// Сравнение пустого массива с непустым
START_TEST(test_empty_vs_nonempty) {
  const char str1[] = "";
  const char str2[] = "Hello";
  size_t n = sizeof(str1);

  int result_std = memcmp(str1, str2, n);
  int result_s21 = lib_memcmp(str1, str2, n);

  ck_assert_int_eq(result_s21, result_std);
}
END_TEST

// Сравнение массива с самим собой
START_TEST(test_self_comparison) {
  const char str[] = "Self test string";
  const char *str_copy = str;
  size_t n = strlen(str);

  int result_std = memcmp(str, str_copy, n);
  int result_s21 = lib_memcmp(str, str_copy, n);

  ck_assert_int_eq(result_s21, result_std);
}
END_TEST

// Сравнение разных типов данных
START_TEST(test_different_data_types) {
  const int arr1[] = {1, 2, 3, 4, 5};
  const float arr2[] = {1.0, 2.0, 3.0, 4.0, 5.0};
  size_t n = sizeof(arr1);

  int result_std = memcmp(arr1, arr2, n);
  int result_s21 = lib_memcmp(arr1, arr2, n);

  ck_assert_int_eq(result_s21, result_std);
}
END_TEST

// Сравнение, при котором одно из значений отрицательное
START_TEST(test_negative_values) {
  const char arr1[] = {1, -2, 3};
  const char arr2[] = {1, 2, 3};
  size_t n = sizeof(arr1);

  int result_std = memcmp(arr1, arr2, n);
  int result_s21 = lib_memcmp(arr1, arr2, n);

  ck_assert_int_eq(result_s21, result_std);
}
END_TEST

Suite *memcmp_suite(void) {
  Suite *s = suite_create("Memcmp Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_standard_case);
  tcase_add_test(tc_core, test_full_match);
  tcase_add_test(tc_core, test_difference_at_start);
  tcase_add_test(tc_core, test_difference_in_middle);
  tcase_add_test(tc_core, test_difference_at_end);
  tcase_add_test(tc_core, test_empty_strings);
  tcase_add_test(tc_core, test_null_bytes);
  tcase_add_test(tc_core, test_different_lengths);
  tcase_add_test(tc_core, test_identical_byte_arrays);
  tcase_add_test(tc_core, test_byte_array_difference);
  tcase_add_test(tc_core, test_zero_size);
  tcase_add_test(tc_core, test_out_of_bounds_memory);
  tcase_add_test(tc_core, test_empty_vs_nonempty);
  tcase_add_test(tc_core, test_self_comparison);
  tcase_add_test(tc_core, test_different_data_types);
  tcase_add_test(tc_core, test_negative_values);

  suite_add_tcase(s, tc_core);
  return s;
}
