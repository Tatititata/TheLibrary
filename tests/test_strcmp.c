#include <check.h>
#include <string.h>

#include "../lib_string.h"

// Тест: строки идентичны
START_TEST(test_strcmp_equal_strings) {
  const char str1[] = "Hello, world!";
  const char str2[] = "Hello, world!";

  int result = lib_strcmp(str1, str2);
  ck_assert_int_eq(result, strcmp(str1, str2));
}
END_TEST

// Тест: первая строка меньше
START_TEST(test_strcmp_first_less) {
  const char str1[] = "Hello";
  const char str2[] = "Hello, world!";

  int result = lib_strcmp(str1, str2);
  ck_assert_int_eq(result, strcmp(str1, str2));
}
END_TEST

// Тест: первая строка больше
START_TEST(test_strcmp_first_greater) {
  const char str1[] = "Hello, world!";
  const char str2[] = "Hello";

  int result = lib_strcmp(str1, str2);
  ck_assert_int_eq(result, strcmp(str1, str2));
}
END_TEST

// Тест: строки пустые
START_TEST(test_strcmp_empty_strings) {
  const char str1[] = "";
  const char str2[] = "";

  int result = lib_strcmp(str1, str2);
  ck_assert_int_eq(result, strcmp(str1, str2));
}
END_TEST

// Тест: одна строка пустая
START_TEST(test_strcmp_one_empty) {
  const char str1[] = "";
  const char str2[] = "Non-empty";

  int result = lib_strcmp(str1, str2);
  ck_assert_int_eq(result, strcmp(str1, str2));

  result = lib_strcmp(str2, str1);
  ck_assert_int_eq(result, strcmp(str2, str1));
}
END_TEST

// Тест: строки различаются одним символом
START_TEST(test_strcmp_one_char_diff) {
  const char str1[] = "Hello";
  const char str2[] = "Hellp";

  int result = lib_strcmp(str1, str2);
  ck_assert_int_eq(result, strcmp(str1, str2));
}
END_TEST

// Тест: строки с разными регистрами
START_TEST(test_strcmp_case_diff) {
  const char str1[] = "hello";
  const char str2[] = "Hello";

  int result = lib_strcmp(str1, str2);
  ck_assert_int_eq(result, strcmp(str1, str2));
}
END_TEST

// Тест: длинные строки одинаковые
START_TEST(test_strcmp_long_equal_strings) {
  char str1[1000];
  char str2[1000];
  for (int i = 0; i < 999; i++) {
    str1[i] = str2[i] = 'a';
  }
  str1[999] = str2[999] = '\0';

  int result = lib_strcmp(str1, str2);
  ck_assert_int_eq(result, strcmp(str1, str2));
}
END_TEST

// Тест: длинные строки, первая больше
START_TEST(test_strcmp_long_first_greater) {
  char str1[1000];
  char str2[1000];
  for (int i = 0; i < 998; i++) {
    str1[i] = str2[i] = 'a';
  }
  str1[998] = 'b';
  str2[998] = 'a';
  str1[999] = str2[999] = '\0';

  int result = lib_strcmp(str1, str2);
  ck_assert_int_eq(result, strcmp(str1, str2));
}
END_TEST

// Тест: длинные строки , вторая больше
START_TEST(test_strcmp_long_second_greater) {
  char str1[1000];
  char str2[1000];
  for (int i = 0; i < 998; i++) {
    str1[i] = str2[i] = 'a';
  }
  str1[998] = 'a';
  str2[998] = 'b';
  str1[999] = str2[999] = '\0';

  int result = lib_strcmp(str1, str2);
  ck_assert_int_eq(result, strcmp(str1, str2));
}
END_TEST

// Тест: строки с символами из ASCII
START_TEST(test_strcmp_ascii_diff) {
  const char str1[] = "abc\x7F";
  const char str2[] = "abc\x80";

  int result = lib_strcmp(str1, str2);
  ck_assert_int_eq(result, strcmp(str1, str2));
}
END_TEST

// Тест: строки с символами нулевого байта
START_TEST(test_strcmp_with_null_byte) {
  const char str1[] = "abc\0def";
  const char str2[] = "abc\0xyz";

  int result = lib_strcmp(str1, str2);
  ck_assert_int_eq(result, strcmp(str1, str2));
}
END_TEST

Suite *strcmp_suite(void) {
  Suite *s = suite_create("lib_strcmp Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_strcmp_equal_strings);
  tcase_add_test(tc_core, test_strcmp_first_less);
  tcase_add_test(tc_core, test_strcmp_first_greater);
  tcase_add_test(tc_core, test_strcmp_empty_strings);
  tcase_add_test(tc_core, test_strcmp_one_empty);
  tcase_add_test(tc_core, test_strcmp_one_char_diff);
  tcase_add_test(tc_core, test_strcmp_case_diff);
  tcase_add_test(tc_core, test_strcmp_long_equal_strings);
  tcase_add_test(tc_core, test_strcmp_long_first_greater);
  tcase_add_test(tc_core, test_strcmp_long_second_greater);
  tcase_add_test(tc_core, test_strcmp_ascii_diff);
  tcase_add_test(tc_core, test_strcmp_with_null_byte);

  suite_add_tcase(s, tc_core);
  return s;
}
