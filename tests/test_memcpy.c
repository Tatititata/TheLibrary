#include <check.h>
#include <string.h>

#include "../lib_string.h"

// Тест копирования строки
START_TEST(test_memcpy_string) {
  char src[] = "Hello, world!";
  char dest[20] = {0};

  lib_memcpy(dest, src, strlen(src) + 1);
  ck_assert_str_eq(dest, "Hello, world!");
  ck_assert_mem_eq(dest, src, strlen(src) + 1);
}
END_TEST

// Тест копирования части массива
START_TEST(test_memcpy_partial_array) {
  char src[] = "123456789";
  char dest[10] = {0};

  lib_memcpy(dest, src, 5);
  ck_assert_mem_eq(dest, src, 5);
}
END_TEST

/// Тест копирования пустого массива
START_TEST(test_memcpy_empty) {
  char src[10] = {0};
  char dest[10] = {0};

  lib_memcpy(dest, src, 0);
  ck_assert_mem_eq(dest, src, 0);
}
END_TEST

// Тест копирования чисел
START_TEST(test_memcpy_numbers) {
  int src[] = {1, 2, 3, 4, 5};
  int dest[5] = {0};

  lib_memcpy(dest, src, sizeof(src));
  ck_assert_mem_eq(dest, src, sizeof(src));
}
END_TEST

// Тест копирования NULL указателей
START_TEST(test_memcpy_null_pointers) {
  const char *src = NULL;
  char *dest = NULL;

  void *lib_result = NULL;

  lib_result = lib_memcpy(dest, src, 0);

  ck_assert_ptr_eq(lib_result, dest);
}
END_TEST

// Тест копирования между непересекающимися областями памяти
START_TEST(test_memcpy_non_overlapping) {
  char src[] = "Non-overlapping test";
  char dest[25] = {0};

  lib_memcpy(dest, src, strlen(src) + 1);
  ck_assert_mem_eq(dest, src, strlen(src) + 1);
}
END_TEST

// Тест копирования из конца массива в начало
START_TEST(test_memcpy_end_to_start) {
  char buffer[20] = "123456789";
  lib_memcpy(buffer, buffer + 5, 4);
  ck_assert_mem_eq(buffer, "678956789", 9);
}
END_TEST

// Тест копирования большого массива
START_TEST(test_memcpy_large_array) {
  char src[1000];
  char dest[1000];

  for (int i = 0; i < 1000; i++) {
    src[i] = (char)(i % 256);
  }

  lib_memcpy(dest, src, 1000);
  ck_assert_mem_eq(dest, src, 1000);
}
END_TEST

Suite *memcpy_suite(void) {
  Suite *s = suite_create("lib_memcpy Tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_memcpy_string);
  tcase_add_test(tc_core, test_memcpy_partial_array);

  tcase_add_test(tc_core, test_memcpy_empty);
  tcase_add_test(tc_core, test_memcpy_numbers);
  tcase_add_test(tc_core, test_memcpy_null_pointers);
  tcase_add_test(tc_core, test_memcpy_non_overlapping);
  tcase_add_test(tc_core, test_memcpy_end_to_start);
  tcase_add_test(tc_core, test_memcpy_large_array);

  suite_add_tcase(s, tc_core);
  return s;
}
