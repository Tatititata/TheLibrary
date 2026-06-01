#include <check.h>
#include <string.h>

#include "../lib_string.h"

START_TEST(to_lower_test1) {
  const char str[] = "DaLgAt2";
  char expected[] = "dalgat2";
  char *got = lib_to_lower(str);
  ck_assert_str_eq(got, expected);
  if (got) free(got);
}
END_TEST

START_TEST(to_lower_test2) {
  const char str[] = "123Q";
  char expected[] = "123q";
  char *got = lib_to_lower(str);
  ck_assert_str_eq(got, expected);
  if (got) free(got);
}
END_TEST

START_TEST(to_lower_test3) {
  const char str[] = "Manafov Dalgat";
  char expected[] = "manafov dalgat";
  char *got = lib_to_lower(str);
  ck_assert_str_eq(got, expected);
  if (got) free(got);
}
END_TEST

START_TEST(to_lower_test4) {
  const char str[] = " ";
  char expected[] = " ";
  char *got = lib_to_lower(str);
  ck_assert_str_eq(got, expected);
  if (got) free(got);
}
END_TEST

START_TEST(to_lower_test5) {
  const char str[] = "";
  char expected[] = "";
  char *got = lib_to_lower(str);
  ck_assert_str_eq(got, expected);
  if (got) free(got);
}
END_TEST

Suite *to_lower_suite(void) {
  Suite *s = suite_create("lib_to_lower Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, to_lower_test1);
  tcase_add_test(tc_core, to_lower_test2);
  tcase_add_test(tc_core, to_lower_test3);
  tcase_add_test(tc_core, to_lower_test4);
  tcase_add_test(tc_core, to_lower_test5);

  suite_add_tcase(s, tc_core);
  return s;
}
