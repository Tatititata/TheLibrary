#include <check.h>
#include <limits.h>
#include <string.h>

#include "../lib_string.h"

START_TEST(test_lib_strerror) {
  ck_assert_str_eq(lib_strerror(0), "Success");
  ck_assert_str_eq(lib_strerror(1), "Operation not permitted");
  ck_assert_str_eq(lib_strerror(2), "No such file or directory");
  ck_assert_str_eq(lib_strerror(3), "No such process");
  ck_assert_str_eq(lib_strerror(4), "Interrupted system call");
  ck_assert_str_eq(lib_strerror(5), "Input/output error");

  ck_assert_str_eq(lib_strerror(-1), "Unknown error -1");
  ck_assert_str_eq(lib_strerror(1000), "Unknown error 1000");
}
END_TEST

Suite *strerror_suite(void) {
  Suite *s = suite_create("lib_strerror Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_lib_strerror);

  suite_add_tcase(s, tc_core);
  return s;
}