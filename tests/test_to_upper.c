#include <check.h>
#include <string.h>

#include "../lib_string.h"

START_TEST(to_upper_test1) {
  const char str[] = "dalgat";
  char expected[] = "DALGAT";
  char *got = lib_to_upper(str);
  ck_assert_str_eq(got, expected);
  if (got) free(got);
}
END_TEST

START_TEST(to_upper_test2) {
  const char str[] = "qwerty";
  char expected[] = "QWERTY";
  char *got = lib_to_upper(str);
  ck_assert_str_eq(got, expected);
  if (got) free(got);
}
END_TEST

START_TEST(to_upper_test3) {
  const char str[] = "5+5";
  char expected[] = "5+5";
  char *got = lib_to_upper(str);
  ck_assert_str_eq(got, expected);
  if (got) free(got);
}
END_TEST

START_TEST(to_upper_test4) {
  const char str[] = " ";
  char expected[] = " ";
  char *got = lib_to_upper(str);
  ck_assert_str_eq(got, expected);
  if (got) free(got);
}
END_TEST

START_TEST(to_upper_test5) {
  const char str[] = "";
  char expected[] = "";
  char *got = lib_to_upper(str);
  ck_assert_str_eq(got, expected);
  if (got) free(got);
}
END_TEST

Suite *upper_suite(void) {
  Suite *s = suite_create("lib_to_upper Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, to_upper_test1);
  tcase_add_test(tc_core, to_upper_test2);
  tcase_add_test(tc_core, to_upper_test3);
  tcase_add_test(tc_core, to_upper_test4);
  tcase_add_test(tc_core, to_upper_test5);

  suite_add_tcase(s, tc_core);
  return s;
}
