#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../lib_string.h"

// Стандартный случай
START_TEST(test_standard_case) {
  const char src[] = "Hello, world!";
  const char str[] = "beautiful ";
  size_t start_idx = 7;

  char *result_s21 = lib_insert(src, str, start_idx);
  char expected[] = "Hello, beautiful world!";

  ck_assert_str_eq(result_s21, expected);
  free(result_s21);
}
END_TEST

// Вставка в начало строки
START_TEST(test_insert_at_start) {
  const char src[] = "world!";
  const char str[] = "Hello, ";
  size_t start_idx = 0;

  char *result_s21 = lib_insert(src, str, start_idx);
  char expected[] = "Hello, world!";

  ck_assert_str_eq(result_s21, expected);
  free(result_s21);
}
END_TEST

// Вставка в конец строки
START_TEST(test_insert_at_end) {
  const char src[] = "Hello, ";
  const char str[] = "world!";
  size_t start_idx = strlen(src);

  char *result_s21 = lib_insert(src, str, start_idx);
  char expected[] = "Hello, world!";

  ck_assert_str_eq(result_s21, expected);
  free(result_s21);
}
END_TEST

// Пустая строка для вставки
START_TEST(test_empty_insert_string) {
  const char src[] = "Hello, world!";
  const char str[] = "";
  size_t start_idx = 5;

  char *result_s21 = lib_insert(src, str, start_idx);
  ck_assert_str_eq(result_s21, src);
  free(result_s21);
}
END_TEST

// Пустая исходная строка
START_TEST(test_empty_src_string) {
  const char src[] = "";
  const char str[] = "Hello!";
  size_t start_idx = 0;

  char *result_s21 = lib_insert(src, str, start_idx);
  ck_assert_str_eq(result_s21, str);
  free(result_s21);
}
END_TEST

// Вставка вне допустимого диапазона
START_TEST(test_insert_out_of_bounds) {
  const char src[] = "Hello, world!";
  const char str[] = "oops!";
  size_t start_idx = strlen(src) + 1;

  char *result_s21 = lib_insert(src, str, start_idx);
  ck_assert_ptr_eq(result_s21, NULL);
}
END_TEST

// Вставка в строку с нулевым байтом
START_TEST(test_insert_with_null_byte) {
  const char src[] = "Hello\0world!";
  const char str[] = "oops!";
  size_t start_idx = 5;

  char *result_s21 = lib_insert(src, str, start_idx);
  char expected[] = "Hellooops!\0world!";

  ck_assert_mem_eq(result_s21, expected, strlen(expected) + 1);
  free(result_s21);
}
END_TEST

// Пустая строка и вставка пустой строки
START_TEST(test_both_empty_strings) {
  const char src[] = "";
  const char str[] = "";
  size_t start_idx = 0;

  char *result_s21 = lib_insert(src, str, start_idx);
  ck_assert_str_eq(result_s21, "");
  free(result_s21);
}
END_TEST

START_TEST(test_insert_into_single) {
  const char src[] = "A";
  const char str[] = "BC";
  size_t start_idx = 1;

  char *result_s21 = lib_insert(src, str, start_idx);
  char expected[] = "ABC";

  ck_assert_str_eq(result_s21, expected);
  free(result_s21);
}
END_TEST

START_TEST(test_insert_empty_into_single) {
  const char src[] = "A";
  const char str[] = "";
  size_t start_idx = 1;

  char *result_s21 = lib_insert(src, str, start_idx);
  ck_assert_str_eq(result_s21, src);
  free(result_s21);
}
END_TEST

START_TEST(test_insert_into_single_at_start) {
  const char src[] = "A";
  const char str[] = "BC";
  size_t start_idx = 0;

  char *result_s21 = lib_insert(src, str, start_idx);
  char expected[] = "BCA";

  ck_assert_str_eq(result_s21, expected);
  free(result_s21);
}
END_TEST

START_TEST(test_insert_empty_into_empty) {
  const char src[] = "";
  const char str[] = "";
  size_t start_idx = 0;

  char *result_s21 = lib_insert(src, str, start_idx);
  ck_assert_str_eq(result_s21, "");
  free(result_s21);
}
END_TEST

START_TEST(test_insert_into_null_src) {
  const char *src = NULL;
  const char str[] = "Hello!";
  size_t start_idx = 0;

  char *result_s21 = lib_insert(src, str, start_idx);
  ck_assert_ptr_eq(result_s21, NULL);
}
END_TEST

START_TEST(test_insert_null_str) {
  const char src[] = "Hello!";
  const char *str = NULL;
  size_t start_idx = 5;

  char *result_s21 = lib_insert(src, str, start_idx);
  ck_assert_ptr_eq(result_s21, NULL);
}
END_TEST

START_TEST(test_insert_null_into_null) {
  const char *src = NULL;
  const char *str = NULL;
  size_t start_idx = 0;

  char *result_s21 = lib_insert(src, str, start_idx);
  ck_assert_ptr_eq(result_s21, NULL);
}
END_TEST

Suite *insert_suite(void) {
  Suite *s = suite_create("Insert Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_standard_case);
  tcase_add_test(tc_core, test_insert_at_start);
  tcase_add_test(tc_core, test_insert_at_end);
  tcase_add_test(tc_core, test_empty_insert_string);
  tcase_add_test(tc_core, test_empty_src_string);
  tcase_add_test(tc_core, test_insert_out_of_bounds);
  tcase_add_test(tc_core, test_insert_with_null_byte);
  tcase_add_test(tc_core, test_both_empty_strings);
  tcase_add_test(tc_core, test_insert_into_single);
  tcase_add_test(tc_core, test_insert_empty_into_single);
  tcase_add_test(tc_core, test_insert_into_single_at_start);
  tcase_add_test(tc_core, test_insert_empty_into_empty);
  tcase_add_test(tc_core, test_insert_into_null_src);
  tcase_add_test(tc_core, test_insert_null_str);
  tcase_add_test(tc_core, test_insert_null_into_null);

  suite_add_tcase(s, tc_core);
  return s;
}
