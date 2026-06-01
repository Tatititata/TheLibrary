#include <check.h>

#include "../lib_string.h"

Suite *insert_suite();
Suite *memchr_suite();
Suite *memcmp_suite();
Suite *memcpy_suite();
Suite *memset_suite();
Suite *sprintf_suite();
Suite *sscanf_suite();
Suite *strchr_suite();
Suite *strcmp_suite();
Suite *strcspn_suite();
Suite *strerror_suite();
Suite *strlen_suite();
Suite *strncat_suite();
Suite *strncmp_suite();
Suite *strncpy_suite();
Suite *strpbrk_suite();
Suite *strrchr_suite();
Suite *strstr_suite();
Suite *strtoi_suite();
Suite *strtok_suite();
Suite *to_lower_suite();
Suite *upper_suite();
Suite *trim_suite();

void run_case(Suite(*test_case)) {
  SRunner *sr = srunner_create(test_case);
  srunner_set_fork_status(sr, CK_NOFORK);
  srunner_run_all(sr, CK_NORMAL);
  srunner_free(sr);
}

void run_tests() {
  Suite *suite_cases[] = {

      insert_suite(),

      memchr_suite(),

      memcmp_suite(),

      memcpy_suite(),

      memset_suite(),

      sprintf_suite(),

      sscanf_suite(),

      strchr_suite(),

      strcmp_suite(),

      strcspn_suite(),

      strerror_suite(),

      strlen_suite(),

      strncat_suite(),

      strncmp_suite(),

      strncpy_suite(),

      strpbrk_suite(),

      strrchr_suite(),

      strstr_suite(),

      strtoi_suite(),

      strtok_suite(),

      to_lower_suite(),

      upper_suite(),

      trim_suite(),

      NULL};

  for (Suite **test_case = suite_cases; *test_case != NULL; test_case++)
    run_case(*test_case);
}

int main() {
  // srand(time(0));
  run_tests();
  return 0;
}
