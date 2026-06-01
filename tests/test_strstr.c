#include <check.h>
#include <string.h>

#include "../lib_string.h"

// Тест: строка содержит подстроку в начале
START_TEST(test_strstr_found_start) {
  const char *str = "hello world";
  const char *pattern = "hello";
  char *result = lib_strstr(str, pattern);
  char *expected = strstr(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка содержит подстроку в середине
START_TEST(test_strstr_found_middle) {
  const char *str = "hello world";
  const char *pattern = "lo wo";
  char *result = lib_strstr(str, pattern);
  char *expected = strstr(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка содержит подстроку в конце
START_TEST(test_strstr_found_end) {
  const char *str = "hello world";
  const char *pattern = "world";
  char *result = lib_strstr(str, pattern);
  char *expected = strstr(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка не содержит подстроку
START_TEST(test_strstr_not_found) {
  const char *str = "hello world";
  const char *pattern = "planet";
  char *result = lib_strstr(str, pattern);
  char *expected = strstr(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: подстрока пустая
START_TEST(test_strstr_empty_pattern) {
  const char *str = "hello world";
  const char *pattern = "";
  char *result = lib_strstr(str, pattern);
  char *expected = strstr(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка пустая
START_TEST(test_strstr_empty_string) {
  const char *str = "";
  const char *pattern = "hello";
  char *result = lib_strstr(str, pattern);
  char *expected = strstr(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка и подстрока совпадают
START_TEST(test_strstr_full_match) {
  const char *str = "hello";
  const char *pattern = "hello";
  char *result = lib_strstr(str, pattern);
  char *expected = strstr(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка содержит несколькоподстроки
START_TEST(test_strstr_multiple_occurrences) {
  const char *str = "banana banana";
  const char *pattern = "banana";
  char *result = lib_strstr(str, pattern);
  char *expected = strstr(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: длинная строка с подстрокой в середине
START_TEST(test_strstr_long_string_with_match) {
  char str[1000];
  for (int i = 0; i < 999; i++) {
    str[i] = (i == 500) ? 'x' : 'a';
  }
  str[999] = '\0';
  const char *pattern = "x";
  char *result = lib_strstr(str, pattern);
  char *expected = strstr(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: подстрока длиннее строки
START_TEST(test_strstr_pattern_longer_than_string) {
  const char *str = "short";
  const char *pattern = "muchlonger";
  char *result = lib_strstr(str, pattern);
  char *expected = strstr(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка содержит повторяющиеся символы
START_TEST(test_strstr_repeated_chars) {
  const char *str = "aaaaaaa";
  const char *pattern = "aaa";
  char *result = lib_strstr(str, pattern);
  char *expected = strstr(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка содержит только пробелы
START_TEST(test_strstr_only_spaces) {
  const char *str = "     ";
  const char *pattern = " ";
  char *result = lib_strstr(str, pattern);
  char *expected = strstr(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка содержит escape
START_TEST(test_strstr_with_escape_sequences) {
  const char *str = "Line1\nLine2\tTab";
  const char *pattern = "\nLine2";
  char *result = lib_strstr(str, pattern);
  char *expected = strstr(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка состоит из двух похожих подстрок
START_TEST(test_strstr_with_to_match_100) {
  const char *str = "ababacdfababaedf";
  const char *pattern = "ababae";
  char *result = lib_strstr(str, pattern);
  char *expected = strstr(str, pattern);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

Suite *strstr_suite(void) {
  Suite *s = suite_create("lib_strstr Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_strstr_with_to_match_100);
  tcase_add_test(tc_core, test_strstr_found_start);
  tcase_add_test(tc_core, test_strstr_found_middle);
  tcase_add_test(tc_core, test_strstr_found_end);
  tcase_add_test(tc_core, test_strstr_not_found);
  tcase_add_test(tc_core, test_strstr_empty_pattern);
  tcase_add_test(tc_core, test_strstr_empty_string);
  tcase_add_test(tc_core, test_strstr_full_match);
  tcase_add_test(tc_core, test_strstr_multiple_occurrences);
  tcase_add_test(tc_core, test_strstr_long_string_with_match);
  tcase_add_test(tc_core, test_strstr_pattern_longer_than_string);
  tcase_add_test(tc_core, test_strstr_repeated_chars);
  tcase_add_test(tc_core, test_strstr_only_spaces);
  tcase_add_test(tc_core, test_strstr_with_escape_sequences);

  suite_add_tcase(s, tc_core);
  return s;
}
