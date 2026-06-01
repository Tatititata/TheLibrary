#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../lib_string.h"

// Тест: символ найден в середине строки
START_TEST(test_positive) {
  const char str[] = " +123";

  ck_assert_int_eq(lib_strtoi(str), atoi(str));
}
END_TEST

START_TEST(test_negative) {
  const char str[] = " -123";

  ck_assert_int_eq(lib_strtoi(str), atoi(str));
}
END_TEST

Suite *strtoi_suite(void) {
  Suite *s = suite_create("lib_strtoi Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_positive);
  tcase_add_test(tc_core, test_negative);

  suite_add_tcase(s, tc_core);
  return s;
}
