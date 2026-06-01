#include <check.h>
#include <string.h>

#include "../lib_string.h"

// Тест: пустая строка
START_TEST(test_strlen_empty_string) {
  const char *str = "";
  lib_size_t result = lib_strlen(str);
  lib_size_t expected = strlen(str);
  ck_assert_uint_eq(result, expected);
}
END_TEST

// Тест: строка из одного символа
START_TEST(test_strlen_single_char) {
  const char *str = "a";
  lib_size_t result = lib_strlen(str);
  lib_size_t expected = strlen(str);
  ck_assert_uint_eq(result, expected);
}
END_TEST

// Тест: строка из нескольких символов
START_TEST(test_strlen_normal_string) {
  const char *str = "Hello, world!";
  lib_size_t result = lib_strlen(str);
  lib_size_t expected = strlen(str);
  ck_assert_uint_eq(result, expected);
}
END_TEST

// Тест: строка с пробелами
START_TEST(test_strlen_with_spaces) {
  const char *str = "   ";
  lib_size_t result = lib_strlen(str);
  lib_size_t expected = strlen(str);
  ck_assert_uint_eq(result, expected);
}
END_TEST

// Тест: строка с escape
START_TEST(test_strlen_escape_sequences) {
  const char *str = "Line1\nLine2\tTab";
  lib_size_t result = lib_strlen(str);
  lib_size_t expected = strlen(str);
  ck_assert_uint_eq(result, expected);
}
END_TEST

// Тест: длинная строка
START_TEST(test_strlen_long_string) {
  char str[1000];
  for (int i = 0; i < 999; i++) {
    str[i] = 'a';
  }
  str[999] = '\0';
  lib_size_t result = lib_strlen(str);
  lib_size_t expected = strlen(str);
  ck_assert_uint_eq(result, expected);
}
END_TEST

// Тест: строка с ASCII
START_TEST(test_strlen_high_ascii) {
  const char *str = "\xC3\xA9";
  lib_size_t result = lib_strlen(str);
  lib_size_t expected = strlen(str);
  ck_assert_uint_eq(result, expected);
}
END_TEST

// Тест: строка снулями внутри
START_TEST(test_strlen_with_null_chars) {
  const char str[] = "abc\0def";
  lib_size_t result = lib_strlen(str);
  lib_size_t expected = strlen(str);
  ck_assert_uint_eq(result, expected);
}
END_TEST

// Тест: строка с числовыми
START_TEST(test_strlen_numeric_string) {
  const char *str = "1234567890";
  lib_size_t result = lib_strlen(str);
  lib_size_t expected = strlen(str);
  ck_assert_uint_eq(result, expected);
}
END_TEST

// Тест: строка из повторяющегося
START_TEST(test_strlen_repeated_chars) {
  const char *str = "aaaaaaa";
  lib_size_t result = lib_strlen(str);
  lib_size_t expected = strlen(str);
  ck_assert_uint_eq(result, expected);
}
END_TEST

// Тест: строка с комбинацией символов и пробелов
START_TEST(test_strlen_mixed_chars_and_spaces) {
  const char *str = "Hello   World";
  lib_size_t result = lib_strlen(str);
  lib_size_t expected = strlen(str);
  ck_assert_uint_eq(result, expected);
}
END_TEST

Suite *strlen_suite(void) {
  Suite *s = suite_create("lib_strlen Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_strlen_empty_string);
  tcase_add_test(tc_core, test_strlen_single_char);
  tcase_add_test(tc_core, test_strlen_normal_string);
  tcase_add_test(tc_core, test_strlen_with_spaces);
  tcase_add_test(tc_core, test_strlen_escape_sequences);
  tcase_add_test(tc_core, test_strlen_long_string);
  tcase_add_test(tc_core, test_strlen_high_ascii);
  tcase_add_test(tc_core, test_strlen_with_null_chars);
  tcase_add_test(tc_core, test_strlen_numeric_string);
  tcase_add_test(tc_core, test_strlen_repeated_chars);
  tcase_add_test(tc_core, test_strlen_mixed_chars_and_spaces);

  suite_add_tcase(s, tc_core);
  return s;
}
