#include <check.h>
#include <string.h>

#include "../lib_string.h"

// Тест: символ найден в начале строки
START_TEST(test_strpbrk_found_start) {
  const char *str = "hello";
  const char *pattern = "he";
  char *result = lib_strpbrk(str, pattern);
  char *expected = strpbrk(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: символ найден в середине строки
START_TEST(test_strpbrk_found_middle) {
  const char *str = "hello";
  const char *pattern = "l";
  char *result = lib_strpbrk(str, pattern);
  char *expected = strpbrk(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: символ найден в конце строки
START_TEST(test_strpbrk_found_end) {
  const char *str = "hello";
  const char *pattern = "o";
  char *result = lib_strpbrk(str, pattern);
  char *expected = strpbrk(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: символ не найден
START_TEST(test_strpbrk_not_found) {
  const char *str = "hello";
  const char *pattern = "xyz";
  char *result = lib_strpbrk(str, pattern);
  char *expected = strpbrk(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: пустой шаблон
START_TEST(test_strpbrk_empty_pattern) {
  const char *str = "hello";
  const char *pattern = "";
  char *result = lib_strpbrk(str, pattern);
  char *expected = strpbrk(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: пустая строка
START_TEST(test_strpbrk_empty_string) {
  const char *str = "";
  const char *pattern = "abc";
  char *result = lib_strpbrk(str, pattern);
  char *expected = strpbrk(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка и шаблон совпадают
START_TEST(test_strpbrk_full_match) {
  const char *str = "abc";
  const char *pattern = "abc";
  char *result = lib_strpbrk(str, pattern);
  char *expected = strpbrk(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка содержит символы из шаблона в начале и конце
START_TEST(test_strpbrk_multiple_matches) {
  const char *str = "abcdef";
  const char *pattern = "fa";
  char *result = lib_strpbrk(str, pattern);
  char *expected = strpbrk(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка содержит только пробелы, а шаблон совпадает
START_TEST(test_strpbrk_only_spaces_match) {
  const char *str = "     ";
  const char *pattern = " ";
  char *result = lib_strpbrk(str, pattern);
  char *expected = strpbrk(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка содержит только пробелы, шаблон не совпадает
START_TEST(test_strpbrk_only_spaces_no_match) {
  const char *str = "     ";
  const char *pattern = "a";
  char *result = lib_strpbrk(str, pattern);
  char *expected = strpbrk(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка содержит escape
START_TEST(test_strpbrk_escape_sequences) {
  const char *str = "Hello\nWorld\t!";
  const char *pattern = "\n\t";
  char *result = lib_strpbrk(str, pattern);
  char *expected = strpbrk(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка с  ASCII
START_TEST(test_strpbrk_high_ascii) {
  const char *str = "\xC3\xA9";
  const char *pattern = "\xA9";
  char *result = lib_strpbrk(str, pattern);
  char *expected = strpbrk(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка и шаблон оба пустые
START_TEST(test_strpbrk_both_empty) {
  const char *str = "";
  const char *pattern = "";
  char *result = lib_strpbrk(str, pattern);
  char *expected = strpbrk(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

Suite *strpbrk_suite(void) {
  Suite *s = suite_create("lib_strpbrk Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_strpbrk_found_start);
  tcase_add_test(tc_core, test_strpbrk_found_middle);
  tcase_add_test(tc_core, test_strpbrk_found_end);
  tcase_add_test(tc_core, test_strpbrk_not_found);
  tcase_add_test(tc_core, test_strpbrk_empty_pattern);
  tcase_add_test(tc_core, test_strpbrk_empty_string);
  tcase_add_test(tc_core, test_strpbrk_full_match);
  tcase_add_test(tc_core, test_strpbrk_multiple_matches);
  tcase_add_test(tc_core, test_strpbrk_only_spaces_match);
  tcase_add_test(tc_core, test_strpbrk_only_spaces_no_match);
  tcase_add_test(tc_core, test_strpbrk_escape_sequences);
  tcase_add_test(tc_core, test_strpbrk_high_ascii);
  tcase_add_test(tc_core, test_strpbrk_both_empty);

  suite_add_tcase(s, tc_core);
  return s;
}
