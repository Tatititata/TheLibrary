#include <check.h>
#include <string.h>

#include "../lib_string.h"

// Стандартный
START_TEST(test_standard_case) {
  const char str[] = "Hello, world!";
  int target = 'o';
  size_t n = strlen(str);

  void *result_std = memchr(str, target, n);
  void *result_s21 = lib_memchr(str, target, n);

  ck_assert_ptr_eq(result_s21, result_std);
}
END_TEST

// Символ отсутствует в строке
START_TEST(test_char_not_found) {
  const char str[] = "Hello, world!";
  int target = 'z';
  size_t n = strlen(str);

  void *result_std = memchr(str, target, n);
  void *result_s21 = lib_memchr(str, target, n);

  ck_assert_ptr_eq(result_s21, result_std);
}
END_TEST

// Символ найден в самом начале строки
START_TEST(test_char_at_start) {
  const char str[] = "Hello, world!";
  int target = 'H';
  size_t n = strlen(str);

  void *result_std = memchr(str, target, n);
  void *result_s21 = lib_memchr(str, target, n);

  ck_assert_ptr_eq(result_s21, result_std);
}
END_TEST

// Символ найден в конце строки
START_TEST(test_char_at_end) {
  const char str[] = "Hello, world!";
  int target = '!';
  size_t n = strlen(str);

  void *result_std = memchr(str, target, n);
  void *result_s21 = lib_memchr(str, target, n);

  ck_assert_ptr_eq(result_s21, result_std);
}
END_TEST

// Пустая строка
START_TEST(test_empty_string) {
  const char str[] = "";
  int target = 'a';
  size_t n = 0;

  void *result_std = memchr(str, target, n);
  void *result_s21 = lib_memchr(str, target, n);

  ck_assert_ptr_eq(result_s21, result_std);
}
END_TEST

// Размер поиска меньше длины строки
START_TEST(test_partial_scan) {
  const char str[] = "Hello, world!";
  int target = 'o';
  size_t n = 5;

  void *result_std = memchr(str, target, n);
  void *result_s21 = lib_memchr(str, target, n);

  ck_assert_ptr_eq(result_s21, result_std);
}
END_TEST

// Символ — нулевой байт
START_TEST(test_null_byte) {
  const char str[] = "Hello\0world!";
  int target = '\0';
  size_t n = sizeof(str);

  void *result_std = memchr(str, target, n);
  void *result_s21 = lib_memchr(str, target, n);

  ck_assert_ptr_eq(result_s21, result_std);
}
END_TEST

// Символ вне диапазона
START_TEST(test_out_of_range_char) {
  const char str[] = "Hello, world!";
  int target = 300;
  size_t n = strlen(str);

  void *result_std = memchr(str, target, n);
  void *result_s21 = lib_memchr(str, target, n);

  ck_assert_ptr_eq(result_s21, result_std);
}
END_TEST

// Целевой символ встречается несколько раз
START_TEST(test_multiple_occurrences) {
  const char str[] = "Hello, world!";
  int target = 'o';
  size_t n = strlen(str);

  void *result_std = memchr(str, target, n);
  void *result_s21 = lib_memchr(str, target, n);

  ck_assert_ptr_eq(result_s21, result_std);
}
END_TEST

// Поиск символа с ограниченным размером и несколькими совпадениями
START_TEST(test_multiple_occurrences_limited_range) {
  const char str[] = "Hello, Hello!";
  int target = 'H';
  size_t n = 6;

  void *result_std = memchr(str, target, n);
  void *result_s21 = lib_memchr(str, target, n);

  ck_assert_ptr_eq(result_s21, result_std);
}
END_TEST

// Целевой символ в середине строки
START_TEST(test_char_in_middle) {
  const char str[] = "abcdef";
  int target = 'd';
  size_t n = strlen(str);

  void *result_std = memchr(str, target, n);
  void *result_s21 = lib_memchr(str, target, n);

  ck_assert_ptr_eq(result_s21, result_std);
}
END_TEST

// Нулевой символ в середине строки (поиск до нуля)
START_TEST(test_null_byte_in_middle) {
  const char str[] = "abc\0def";
  int target = 'd';
  size_t n = strlen(str) + 1;

  void *result_std = memchr(str, target, n);
  void *result_s21 = lib_memchr(str, target, n);

  ck_assert_ptr_eq(result_s21, result_std);
}
END_TEST

// Поиск за пределами строки
START_TEST(test_out_of_bounds) {
  const char str[] = "Hello, world!";
  int target = 'w';
  size_t n = sizeof(str);

  void *result_std = memchr(str, target, n);
  void *result_s21 = lib_memchr(str, target, n);

  ck_assert_ptr_eq(result_s21, result_std);
}
END_TEST

// Пустой массив с ненулевым размером
START_TEST(test_empty_buffer_with_size) {
  const char str[] = {'\0', '\0', '\0', '\0', '\0'};

  int target = 'x';
  size_t n = 5;

  void *result_std = memchr(str, target, n);
  void *result_s21 = lib_memchr(str, target, n);

  ck_assert_ptr_eq(result_s21, result_std);
}
END_TEST

Suite *memchr_suite(void) {
  Suite *s = suite_create("Memchr Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_standard_case);
  tcase_add_test(tc_core, test_char_not_found);
  tcase_add_test(tc_core, test_char_at_start);
  tcase_add_test(tc_core, test_char_at_end);
  tcase_add_test(tc_core, test_empty_string);
  tcase_add_test(tc_core, test_partial_scan);
  tcase_add_test(tc_core, test_null_byte);
  tcase_add_test(tc_core, test_out_of_range_char);
  tcase_add_test(tc_core, test_multiple_occurrences);
  tcase_add_test(tc_core, test_multiple_occurrences_limited_range);
  tcase_add_test(tc_core, test_char_in_middle);
  tcase_add_test(tc_core, test_null_byte_in_middle);
  tcase_add_test(tc_core, test_out_of_bounds);
  tcase_add_test(tc_core, test_empty_buffer_with_size);

  suite_add_tcase(s, tc_core);
  return s;
}
