#include <check.h>
#include <string.h>

#include "../lib_string.h"

START_TEST(aboba_test) {
  char res[] = "dalgat";
  char expected[] = "dalgat";
  char replace = 's';
  lib_size_t n_byte = 6;

  lib_memset(res, replace, n_byte);
  memset(expected, replace, n_byte);

  ck_assert_str_eq(res, expected);
}
END_TEST

START_TEST(zero_byte) {
  char res[] = "dalgat";
  char expected[] = "dalgat";
  char replace = 's';
  lib_size_t n_byte = 0;

  lib_memset(res, replace, n_byte);
  memset(expected, replace, n_byte);

  ck_assert_str_eq(res, expected);
}
END_TEST
START_TEST(empty) {
  char res[] = "";
  char expected[] = "";
  char replace = '\0';
  lib_size_t n_byte = 0;

  lib_memset(res, replace, n_byte);
  memset(expected, replace, n_byte);

  ck_assert_str_eq(res, expected);
}
END_TEST

START_TEST(replace_on_register_sim) {
  char res[] = "dalgat";
  char expected[] = "dalgat";
  char replace = 'D';
  lib_size_t n_byte = 3;

  lib_memset(res, replace, n_byte);
  memset(expected, replace, n_byte);

  ck_assert_str_eq(res, expected);
}
END_TEST

START_TEST(replace_on_register_num) {
  char res[] = "1alga7";
  char expected[] = "1alga7";
  char replace = '1';
  lib_size_t n_byte = 6;

  lib_memset(res, replace, n_byte);
  memset(expected, replace, n_byte);

  ck_assert_str_eq(res, expected);
}
END_TEST

START_TEST(long_string) {
  char res[] =
      "dalgat[MafafNfefAFeOV oapisjdfpoi asjdfoij ouh12oi3 uh12i3 "
      "DsmaldmaAmfefLfmkemGmekgAfmkeT).dA";
  char expected[] =
      "dalgat[MafafNfefAFeOV oapisjdfpoi asjdfoij ouh12oi3 uh12i3 "
      "DsmaldmaAmfefLfmkemGmekgAfmkeT).dA";
  char replace = '1';
  lib_size_t n_byte = 5;

  lib_memset(res, replace, n_byte);
  memset(expected, replace, n_byte);

  ck_assert_str_eq(res, expected);
}
END_TEST

Suite *memset_suite(void) {
  Suite *s = suite_create("lib_memset Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, aboba_test);
  tcase_add_test(tc_core, zero_byte);
  tcase_add_test(tc_core, empty);
  tcase_add_test(tc_core, replace_on_register_sim);
  tcase_add_test(tc_core, replace_on_register_num);
  tcase_add_test(tc_core, long_string);

  suite_add_tcase(s, tc_core);
  return s;
}
