#include <check.h>
#include <string.h>

#include "../lib_string.h"

// Тест: строка разбивается на токены
START_TEST(test_strtok_basic) {
  char str[] = "Hello, world!";
  char str_copy[] = "Hello, world!";
  const char *delim = " ,!";
  char *result = lib_strtok(str, delim);
  char *expected = strtok(str_copy, delim);
  while (result != lib_NULL && expected != lib_NULL) {
    ck_assert_str_eq(result, expected);
    result = lib_strtok(lib_NULL, delim);
    expected = strtok(lib_NULL, delim);
  }
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка состоит только из разделителей
START_TEST(test_strtok_only_delimiters) {
  char str[] = ",,,!!!";
  char str_copy[] = ",,,!!!";
  const char *delim = " ,!";
  char *result = lib_strtok(str, delim);
  char *expected = strtok(str_copy, delim);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка без разделителей
START_TEST(test_strtok_no_delimiters) {
  char str[] = "onetoken";
  char str_copy[] = "onetoken";
  const char *delim = ",";
  char *result = lib_strtok(str, delim);
  char *expected = strtok(str_copy, delim);
  ck_assert_str_eq(result, expected);
}
END_TEST

// Тест: пустая строка
START_TEST(test_strtok_empty_string) {
  char str[] = "";
  char str_copy[] = "";
  const char *delim = " ,!";
  char *result = lib_strtok(str, delim);
  char *expected = strtok(str_copy, delim);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: несколько последовательных вызовов на разных строках
START_TEST(test_strtok_multiple_calls) {
  char str1[] = "Hello, world!";
  char str1_copy[] = "Hello, world!";
  char str2[] = "Another example";
  char str2_copy[] = "Another example";
  const char *delim = " ,!";

  char *result1 = lib_strtok(str1, delim);
  char *expected1 = strtok(str1_copy, delim);
  while (result1 != lib_NULL && expected1 != lib_NULL) {
    ck_assert_str_eq(result1, expected1);
    result1 = lib_strtok(lib_NULL, delim);
    expected1 = strtok(lib_NULL, delim);
  }
  ck_assert_ptr_eq(result1, expected1);

  char *result2 = lib_strtok(str2, delim);
  char *expected2 = strtok(str2_copy, delim);
  while (result2 != lib_NULL && expected2 != lib_NULL) {
    ck_assert_str_eq(result2, expected2);
    result2 = lib_strtok(lib_NULL, delim);
    expected2 = strtok(lib_NULL, delim);
  }
  ck_assert_ptr_eq(result2, expected2);
}
END_TEST

// Тест: строка содержит только один разделитель
START_TEST(test_strtok_single_delimiter) {
  char str[] = ",";
  const char *delim = ",";
  char *result = lib_strtok(str, delim);
  char *expected = strtok(str, delim);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка содержит несколько подряд идущих разделителей
START_TEST(test_strtok_consecutive_delimiters) {
  char str[] = "Hello,,world!";
  char str_copy[] = "Hello,,world!";
  const char *delim = ",";
  char *result = lib_strtok(str, delim);
  char *expected = strtok(str_copy, delim);
  while (result != lib_NULL && expected != lib_NULL) {
    ck_assert_str_eq(result, expected);
    result = lib_strtok(lib_NULL, delim);
    expected = strtok(lib_NULL, delim);
  }
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка с пробелами как разделителями
START_TEST(test_strtok_space_delimiters) {
  char str[] = "Hello  world test ";
  char str_copy[] = "Hello  world test ";
  const char *delim = " ";
  char *result = lib_strtok(str, delim);
  char *expected = strtok(str_copy, delim);
  while (result != lib_NULL && expected != lib_NULL) {
    ck_assert_str_eq(result, expected);
    result = lib_strtok(lib_NULL, delim);
    expected = strtok(lib_NULL, delim);
  }
  ck_assert_ptr_eq(result, expected);
}
END_TEST

// Тест: строка заканчивается разделителем
START_TEST(test_strtok_ends_with_delimiter) {
  char str[] = "Hello,world,";
  char str_copy[] = "Hello,world,";
  const char *delim = ",";
  char *result = lib_strtok(str, delim);
  char *expected = strtok(str_copy, delim);
  while (result != lib_NULL && expected != lib_NULL) {
    ck_assert_str_eq(result, expected);
    result = lib_strtok(lib_NULL, delim);
    expected = strtok(lib_NULL, delim);
  }
  ck_assert_ptr_eq(result, expected);
}
END_TEST

Suite *strtok_suite(void) {
  Suite *s = suite_create("lib_strtok Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_strtok_basic);
  tcase_add_test(tc_core, test_strtok_only_delimiters);
  tcase_add_test(tc_core, test_strtok_no_delimiters);
  tcase_add_test(tc_core, test_strtok_empty_string);
  tcase_add_test(tc_core, test_strtok_multiple_calls);
  tcase_add_test(tc_core, test_strtok_single_delimiter);
  tcase_add_test(tc_core, test_strtok_consecutive_delimiters);

  tcase_add_test(tc_core, test_strtok_space_delimiters);
  tcase_add_test(tc_core, test_strtok_ends_with_delimiter);

  suite_add_tcase(s, tc_core);
  return s;
}
