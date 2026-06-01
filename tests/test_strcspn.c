#include <check.h>
#include <string.h>

#include "../lib_string.h"

// Тест: символ найден в середине строки
START_TEST(test_strcspn_found_middle) {
  const char str1[] = "Hello, world!";
  const char str2[] = "ow";

  lib_size_t result = lib_strcspn(str1, str2);
  ck_assert_int_eq(result, strcspn(str1, str2));
}
END_TEST

// Тест: символ найден в начале строки
START_TEST(test_strcspn_found_start) {
  const char str1[] = "Hello, world!";
  const char str2[] = "H";

  lib_size_t result = lib_strcspn(str1, str2);
  ck_assert_int_eq(result, strcspn(str1, str2));
}
END_TEST

// Тест: символ найден в конце строки
START_TEST(test_strcspn_found_end) {
  const char str1[] = "Hello, world!";
  const char str2[] = "!";

  lib_size_t result = lib_strcspn(str1, str2);
  ck_assert_int_eq(result, strcspn(str1, str2));
}
END_TEST

// Тест: символ не найден
START_TEST(test_strcspn_not_found) {
  const char str1[] = "Hello, world!";
  const char str2[] = "z";

  lib_size_t result = lib_strcspn(str1, str2);
  ck_assert_int_eq(result, strcspn(str1, str2));
}
END_TEST

// Тест: пустая строка поиска
START_TEST(test_strcspn_empty_search) {
  const char str1[] = "Hello, world!";
  const char str2[] = "";

  lib_size_t result = lib_strcspn(str1, str2);
  ck_assert_int_eq(result, strcspn(str1, str2));
}
END_TEST

// Тест: строка поиска содержит все символы исходной строки
START_TEST(test_strcspn_full_match) {
  const char str1[] = "abcdef";
  const char str2[] = "abcdef";

  lib_size_t result = lib_strcspn(str1, str2);
  ck_assert_int_eq(result, strcspn(str1, str2));
}
END_TEST

// Тест: строка поиска содержит символы,которых нет в исходной
START_TEST(test_strcspn_no_overlap) {
  const char str1[] = "abcdef";
  const char str2[] = "xyz";

  lib_size_t result = lib_strcspn(str1, str2);
  ck_assert_int_eq(result, strcspn(str1, str2));
}
END_TEST

// Тест: исходная строка состоит толькоиз пробелов
START_TEST(test_strcspn_only_spaces) {
  const char str1[] = "     ";
  const char str2[] = " ";

  lib_size_t result = lib_strcspn(str1, str2);
  ck_assert_int_eq(result, strcspn(str1, str2));
}
END_TEST

// Тест: строка поиска состоит из символов с кодировкой
START_TEST(test_strcspn_high_ascii) {
  const char str1[] = "Hello\xFFworld";
  const char str2[] = "\xFF";

  lib_size_t result = lib_strcspn(str1, str2);
  ck_assert_int_eq(result, strcspn(str1, str2));
}
END_TEST

// Тест: символ найден в длинной строкe
START_TEST(test_strcspn_first_char_in_long_string) {
  char str1[1000];
  memset(str1, 'a', 999);
  str1[0] = 'b';
  str1[999] = '\0';

  const char str2[] = "b";

  lib_size_t result = lib_strcspn(str1, str2);
  ck_assert_int_eq(result, strcspn(str1, str2));
}
END_TEST

Suite *strcspn_suite(void) {
  Suite *s = suite_create("lib_strcspn Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_strcspn_found_middle);
  tcase_add_test(tc_core, test_strcspn_found_start);
  tcase_add_test(tc_core, test_strcspn_found_end);
  tcase_add_test(tc_core, test_strcspn_not_found);
  tcase_add_test(tc_core, test_strcspn_empty_search);
  tcase_add_test(tc_core, test_strcspn_full_match);
  tcase_add_test(tc_core, test_strcspn_no_overlap);
  tcase_add_test(tc_core, test_strcspn_only_spaces);
  tcase_add_test(tc_core, test_strcspn_high_ascii);
  tcase_add_test(tc_core, test_strcspn_first_char_in_long_string);

  suite_add_tcase(s, tc_core);
  return s;
}
