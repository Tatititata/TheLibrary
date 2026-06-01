#include <check.h>
#include <locale.h>
#include <stdint.h>
#include <wchar.h>

#include "../lib_sprintf.h"

START_TEST(simple_int) {
  char str1[1024];
  char str2[1024];

  const char *format = "must be 100 :  %d";
  int val = 100;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(precision_int) {
  char str1[1024];
  char str2[1024];

  const char *format = "%*.5d";
  int val = 100;
  ck_assert_int_eq(lib_sprintf(str1, format, 5, val),
                   sprintf(str2, format, 5, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(width_int) {
  char str1[1024];
  char str2[1024];

  const char *format = "%5d";
  int val = 100;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(width_precision_int) {
  char str1[1024];
  char str2[1024];

  const char *format = "%5.5d";
  int val = 100;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(negative_width_int) {
  char str1[1024];
  char str2[1024];

  const char *format = "%-5d";
  int val = 100;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(positive_width_int) {
  char str1[1024];
  char str2[1024];

  const char *format = "%+5d";
  int val = 100;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(zero_plus_width_int) {
  char str1[1024];
  char str2[1024];

  const char *format = "%05d";
  int val = 100;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(star_width_int) {
  char str1[1024];
  char str2[1024];

  const char *format = "%0*d";
  int val = 100;
  ck_assert_int_eq(lib_sprintf(str1, format, 6, val),
                   sprintf(str2, format, 6, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(star_precision_int) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.*d";
  int val = 100;
  ck_assert_int_eq(lib_sprintf(str1, format, 6, val),
                   sprintf(str2, format, 6, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(all_flags_int) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.*d %4.*d %10d %01d";
  int val = 100;
  ck_assert_int_eq(lib_sprintf(str1, format, 6, 10, val, 167, -110, -234556),
                   sprintf(str2, format, 6, 10, val, 167, -110, -234556));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(long_int) {
  char str1[1024];
  char str2[1024];

  const char *format = "%-17.11ld";
  long int val = 2345678907689;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(short_int) {
  char str1[1024];
  char str2[1024];

  const char *format = "%+17.11hd";
  short int val = -567;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(space_int) {
  char str1[1024];
  char str2[1024];

  const char *format = "% d";
  short int val = 2034;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(zero_prec_int) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.0d";
  short int val = -567;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(simple_e) {
  char str1[1024];
  char str2[1024];

  const char *format = "%e";
  double val = 123.271;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(long_e) {
  char str1[1024];
  char str2[1024];

  const char *format = "%Le";
  long double val = 123.271;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(zero_precision_e) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.0Le";
  long double val = 123.271;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(empty_precision_e) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.Le";
  long double val = 123.000123124;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(big_precision_e) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.16Le";
  long double val = -123.00012124;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(many_e) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.16Le%e%e%e";
  long double val = -123.00012124;
  ck_assert_int_eq(lib_sprintf(str1, format, val, 222.2222, 666., -555.125),
                   sprintf(str2, format, val, 222.2222, 666., -555.125));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(manyEe) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.16Le%e%E%E";
  long double val = -123.00012124;
  ck_assert_int_eq(lib_sprintf(str1, format, val, 222.2222, 666., -555.125),
                   sprintf(str2, format, val, 222.2222, 666., -555.125));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(int_e) {
  char str1[1024];
  char str2[1024];

  const char *format = "%Le";
  long double val = -123123;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(e_many) {
  char str1[1024];
  char str2[1024];
  const char *format = "% .0e %.le %Le %e %le %Le";
  float val = 0;
  double val1 = 0;
  long double val2 = 3515315.153151;
  float val3 = 5.5;
  double val4 = 0.094913941;
  long double val5 = 95919539159.53151351131;
  ck_assert_int_eq(lib_sprintf(str1, format, val, val1, val2, val3, val4, val5),
                   sprintf(str2, format, val, val1, val2, val3, val4, val5));

  ck_assert_str_eq(str1, str2);
}

START_TEST(unsigned_simple) {
  char str1[1024];
  char str2[1024];

  const char *format = "%u";
  unsigned int val = 123123;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(unsigned_width) {
  char str1[1024];
  char str2[1024];

  const char *format = "%15u";
  unsigned int val = 123123;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(unsigned_precision) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.15u";
  unsigned int val = 123123;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(unsigned_minus) {
  char str1[1024];
  char str2[1024];

  const char *format = "%-15u";
  unsigned int val = 123123;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(unsigned_plus) {
  char str1[1024];
  char str2[1024];

  const char *format = "%-15u";
  unsigned int val = 123123;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(unsigned_6) {
  char str1[1024];
  char str2[1024];

  const char *format = "% -15.5u";
  unsigned int val = 123123;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(unsigned_8) {
  char str1[1024];
  char str2[1024];

  const char *format = "%lu";
  unsigned long int val = 123123;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(unsigned_ultimate) {
  char str1[1024];
  char str2[1024];

  const char *format = "%lu, %u, %hu, %.5u, %5.u";
  unsigned long int val = 949149114140;
  ck_assert_int_eq(
      lib_sprintf(str1, format, val, (unsigned)14, (unsigned short)1441,
                  (unsigned)14414, (unsigned)9681),
      sprintf(str2, format, val, (unsigned)14, (unsigned short)1441,
              (unsigned)14414, (unsigned)9681));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(octal_1) {
  char str1[1024];
  char str2[1024];

  const char *format = "%15o";
  int val = 123123;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(octal_long) {
  char str1[1024];
  char str2[1024];

  const char *format = "%lo";
  long int val = 949149114140;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(octal_short) {
  char str1[1024];
  char str2[1024];

  const char *format = "%ho";
  unsigned short int val = 1234;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(octal_4) {
  char str1[1024];
  char str2[1024];

  const char *format = "%o";
  unsigned short int val = 0;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(octal_5) {
  char str1[1024];
  char str2[1024];

  const char *format = "%-5.15o";
  unsigned short int val = 1245;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(octal_6) {
  char str1[1024];
  char str2[1024];

  const char *format = "%#o";
  unsigned short int val = 1245;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(octal_7) {
  char str1[1024];
  char str2[1024];

  const char *format = "%lo, %o, %ho, %.5o, %5.o";
  long int val = 949149114140;
  ck_assert_int_eq(
      lib_sprintf(str1, format, val, (unsigned short)14, (unsigned short)1441,
                  (unsigned short)14414, (unsigned short)9681),
      sprintf(str2, format, val, (unsigned short)14, (unsigned short)1441,
              (unsigned short)14414, (unsigned short)9681));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(octal_8) {
  char str1[1024];
  char str2[1024];

  const char *format = "%o";
  unsigned int val = -1245;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(hex_1) {
  char str1[1024];
  char str2[1024];

  const char *format = "%x";
  unsigned int val = 8912451;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(hex_2) {
  char str1[1024];
  char str2[1024];

  const char *format = "%15x";
  unsigned int val = 8912451;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(hex_3) {
  char str1[1024];
  char str2[1024];

  const char *format = "%#15X";
  unsigned int val = 8912451;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(hex_12) {
  char str1[1024];
  char str2[1024];

  const char *format = "%-.15x";
  unsigned int val = 8912451;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(hex_4) {
  char str1[1024];
  char str2[1024];

  const char *format = "%lx, %x, %hx, %.5x, %5.x";
  long int val = 949149114140;
  ck_assert_int_eq(
      lib_sprintf(str1, format, val, 14, (unsigned short)1441, 14414, 9681),
      sprintf(str2, format, val, 14, (unsigned short)1441, 14414, 9681));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(hex_5) {
  char str1[1024];
  char str2[1024];

  const char *format = "%lx, %x, %hx, %.5x, %5.x";
  long int val = 949149114140;
  ck_assert_int_eq(
      lib_sprintf(str1, format, val, 14, (unsigned short)0, 14414, 9681),
      sprintf(str2, format, val, 14, (unsigned short)0, 14414, 9681));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(hex_6) {
  char str1[1024];
  char str2[1024];

  const char *format = "%lx, %#x, %hx, %#.5x, %5.x";
  long int val = 949149114140;
  ck_assert_int_eq(
      lib_sprintf(str1, format, val, 14, (unsigned short)0, 14414, 9681),
      sprintf(str2, format, val, 14, (unsigned short)0, 14414, 9681));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(hex_7) {
  char str1[1024];
  char str2[1024];

  const char *format = "%lX, %#x, %hx, %#.5x, %5.X";
  long int val = 949149114140;
  ck_assert_int_eq(
      lib_sprintf(str1, format, val, 14, (unsigned short)0, 0, 9681),
      sprintf(str2, format, val, 14, (unsigned short)0, 0, 9681));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(hex_8) {
  char str1[1024];
  char str2[1024];

  const char *format = "%-5.15x";
  unsigned int val = 16;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(simple_g) {
  char str1[1024];
  char str2[1024];

  const char *format = "%g";
  double val = 123.456;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(precision_g) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.5g";
  double val = 0.00012345;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(simple_c) {
  char str1[1024];
  char str2[1024];

  const char *format = "%c";
  char val = 'A';
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(multiple_c) {
  char str1[1024];
  char str2[1024];

  const char *format = "%c %c %c";
  char val1 = 'X', val2 = 'Y', val3 = 'Z';
  ck_assert_int_eq(lib_sprintf(str1, format, val1, val2, val3),
                   sprintf(str2, format, val1, val2, val3));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(simple_s) {
  char str1[1024];
  char str2[1024];

  const char *format = "%s";
  char *val = "Hello, world!";
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(width_s) {
  char str1[1024];
  char str2[1024];

  const char *format = "%20s";
  char *val = "Hello";
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(simple_p) {
  char str1[1024];
  char str2[1024];

  const char *format = "%p";
  void *val = (void *)0x12345;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(simple_f) {
  char str1[1024];
  char str2[1024];

  const char *format = "%f";
  double val = 123.456;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(precision_f) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.5f";
  double val = 123.456789;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(large_number_uppercase_g) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.6G";
  double val = 987654321.123456;

  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(small_number_uppercase_g) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.4G";
  double val = 0.0000123456;

  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(count_written_chars_n) {
  char str1[1024];
  char str2[1024];
  int count1 = 0, count2 = 0;

  const char *format = "Hello, world! %n";
  lib_sprintf(str1, format, &count1);
  sprintf(str2, format, &count2);

  ck_assert_int_eq(count1, count2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(multiple_n_specifiers) {
  char str1[1024];
  char str2[1024];
  int count1[3] = {0}, count2[3] = {0};

  const char *format = "Test %d%n, %% another %s%n, and final %f%n";
  lib_sprintf(str1, format, 42, &count1[0], "string", &count1[1], 3.14,
              &count1[2]);
  sprintf(str2, format, 42, &count2[0], "string", &count2[1], 3.14, &count2[2]);

  ck_assert_int_eq(count1[0], count2[0]);
  ck_assert_int_eq(count1[1], count2[1]);
  ck_assert_int_eq(count1[2], count2[2]);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(f_3) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.1f";
  double val = 2.99;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(f_4) {
  char str1[1024];
  char str2[1024];
  const char *format = "% .0f %.lf %Lf %f %lf %Lf";
  float val = 0;
  double val1 = 0;
  long double val2 = 3515315.953151;
  float val3 = 5.5;
  double val4 = 9851.51351;
  long double val5 = 95919539159.93151351131;
  ck_assert_int_eq(lib_sprintf(str1, format, val, val1, val2, val3, val4, val5),
                   sprintf(str2, format, val, val1, val2, val3, val4, val5));
  ck_assert_str_eq(str1, str2);
}

START_TEST(g_1) {
  char str1[1024];
  char str2[1024];

  const char *format = "%g";
  double val = 0.50500;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(g_2) {
  char str1[1024];
  char str2[1024];

  const char *format = "%g";
  double val = 1254.7891;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(g_3) {
  char str1[1024];
  char str2[1024];

  const char *format = "%G";
  double val = 1254.7891;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(g_4) {
  char str1[1024];
  char str2[1024];

  const char *format = "%G";
  double val = 0.50500;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(g_5) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.5G";
  double val = 0.50500;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(g_6) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.5g";
  double val = 0.123000;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(g_7) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.0g";
  double val = 0.123000;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST
START_TEST(g_8) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.5g";
  double val = 0.00000004;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST
START_TEST(g_9) {
  char str1[1024];
  char str2[1024];

  const char *format = "%5.5g";
  double val = 0.00000004;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(g_10) {
  char str1[1024];
  char str2[1024];

  const char *format = "%5.5Lg";
  long double val = 0.00000004;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(g_11) {
  char str1[1024];
  char str2[1024];

  const char *format = "%LG %g %G %Lg %.5g %g";
  long double hex = 0.000005;
  double hex1 = 41.1341;
  double hex2 = 848.9000;
  long double hex3 = 0.0843;
  double hex4 = 0.0005;
  double hex5 = 0.8481481;
  ck_assert_int_eq(lib_sprintf(str1, format, hex, hex1, hex2, hex3, hex4, hex5),
                   sprintf(str2, format, hex, hex1, hex2, hex3, hex4, hex5));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(g_12) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.5g";
  double val = 3000.101;
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(g_13) {
  char str1[1024];
  char str2[1024];

  const char *format = "%LG %g %G %Lg %.5g %g";
  long double hex = -0.000005;
  double hex1 = 41.1341;
  double hex2 = -848.9000;
  long double hex3 = 0.0843;
  double hex4 = 0.0005;
  double hex5 = 0.8481481;
  ck_assert_int_eq(lib_sprintf(str1, format, hex, hex1, hex2, hex3, hex4, hex5),
                   sprintf(str2, format, hex, hex1, hex2, hex3, hex4, hex5));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(char_simple) {
  char str1[1024];
  char str2[1024];

  const char *format = "%c";
  char val = 'A';
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(char_presicion) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.12c";
  char val = 'A';
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(char_flags) {
  char str1[1024];
  char str2[1024];

  const char *format = "%-5.12c";
  char val = 'A';
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST
START_TEST(char_flags2) {
  char str1[1024];
  char str2[1024];

  const char *format = "%5.12c";
  char val = 'A';
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(char_many) {
  char str1[1024];
  char str2[1024];

  const char *format = "%-5.3cHello, World!";
  char val = 'c';
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(g_spec) {
  char str1[1024] = {0};
  char str2[1024] = {0};

  const char *format = "%g %g %g %g %g";
  float val1 = 0, val2 = 5, val3 = 50, val4 = 5000000000,
        val5 = 1234567989123456789;
  ck_assert_int_eq(lib_sprintf(str1, format, val1, val2, val3, val4, val5),
                   sprintf(str2, format, val1, val2, val3, val4, val5));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(g1_spec) {
  char str1[1024] = {0};
  char str2[1024] = {0};

  const char *format = "%7g %0.3g %10g %.8g %2.2g";

  float val1 = 0.000000000000001, val2 = .5555555555, val3 = 50,
        val4 = 5000000000.0000000555555, val5 = 1234567989.123456798123456789;
  ck_assert_int_eq(lib_sprintf(str1, format, val1, val2, val3, val4, val5),
                   sprintf(str2, format, val1, val2, val3, val4, val5));
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(g2_spec) {
  char str1[1024] = {0};
  char str2[1024] = {0};
  const char *format = "%7g %0.3g %10g %.8g %2.2g";
  float val1 = 0.000000000000001, val2 = .5555555555, val3 = 50,
        val4 = 5000000000.0000000555555, val5 = 1234567989.123456798123456789;
  ck_assert_int_eq(lib_sprintf(str1, format, val1, val2, val3, val4, val5),
                   sprintf(str2, format, val1, val2, val3, val4, val5));
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(g3_spec) {
  char str1[1024] = {0};
  char str2[1024] = {0};
  const char *format = "%g %g %g %g %g";

  float val1 = 0.000000000000001, val2 = .5555555555, val3 = 50,
        val4 = 5000000000.0000000555555, val5 = 1234567989.123456798123456789;
  ck_assert_int_eq(lib_sprintf(str1, format, val1, val2, val3, val4, val5),
                   sprintf(str2, format, val1, val2, val3, val4, val5));
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(string) {
  char str1[1024];
  char str2[1024];

  const char *format = "%s";
  char *val = "Hello, World";
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}

START_TEST(string2) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.15s";
  char *val = "Hello, World";
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}
START_TEST(string3) {
  char str1[1024];
  char str2[1024];

  const char *format = "%-5.15s";
  char *val = "Hello, World";
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}

START_TEST(string4) {
  char str1[1024];
  char str2[1024];

  const char *format = "%-40.15s";
  char *val = "Hello, World";
  ck_assert_int_eq(lib_sprintf(str1, format, val), sprintf(str2, format, val));

  ck_assert_str_eq(str1, str2);
}

START_TEST(null_ptr) {
  char str1[1024];
  char str2[1024];

  const char *format = "%p";
  char *ptr = lib_NULL;
  ck_assert_int_eq(lib_sprintf(str1, format, ptr), sprintf(str2, format, ptr));

  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(ptr) {
  char str1[1024];
  char str2[1024];

  const char *format = "%p";
  int val = 5;
  int *ptr = &val;
  ck_assert_int_eq(lib_sprintf(str1, format, ptr), sprintf(str2, format, ptr));

  ck_assert_str_eq(str1, str2);
}
END_TEST
START_TEST(ptr_width) {
  char str1[1024];
  char str2[1024];

  const char *format = "%15p";
  int val = 5;
  int *ptr = &val;
  ck_assert_int_eq(lib_sprintf(str1, format, ptr), sprintf(str2, format, ptr));

  ck_assert_str_eq(str1, str2);
}
END_TEST
START_TEST(ptr_pre) {
  char str1[1024];
  char str2[1024];

  const char *format = "%.15p";
  int val = 5;
  int *ptr = &val;
  ck_assert_int_eq(lib_sprintf(str1, format, ptr), sprintf(str2, format, ptr));

  ck_assert_str_eq(str1, str2);
}
END_TEST

Suite *sprintf_suite(void) {
  Suite *s = suite_create("lib_Sprintf Tests");
  TCase *tc_core = tcase_create("Core");
  tcase_add_test(tc_core, simple_int);
  tcase_add_test(tc_core, precision_int);
  tcase_add_test(tc_core, width_int);
  tcase_add_test(tc_core, width_precision_int);
  tcase_add_test(tc_core, negative_width_int);
  tcase_add_test(tc_core, positive_width_int);
  tcase_add_test(tc_core, zero_plus_width_int);
  tcase_add_test(tc_core, star_width_int);
  tcase_add_test(tc_core, star_precision_int);
  tcase_add_test(tc_core, all_flags_int);
  tcase_add_test(tc_core, long_int);
  tcase_add_test(tc_core, short_int);
  tcase_add_test(tc_core, space_int);
  tcase_add_test(tc_core, zero_prec_int);
  tcase_add_test(tc_core, simple_e);
  tcase_add_test(tc_core, long_e);
  tcase_add_test(tc_core, zero_precision_e);
  tcase_add_test(tc_core, empty_precision_e);
  tcase_add_test(tc_core, big_precision_e);
  tcase_add_test(tc_core, manyEe);
  tcase_add_test(tc_core, many_e);
  tcase_add_test(tc_core, int_e);
  tcase_add_test(tc_core, e_many);
  tcase_add_test(tc_core, unsigned_simple);
  tcase_add_test(tc_core, unsigned_width);
  tcase_add_test(tc_core, unsigned_precision);
  tcase_add_test(tc_core, unsigned_minus);
  tcase_add_test(tc_core, unsigned_plus);
  tcase_add_test(tc_core, unsigned_6);
  tcase_add_test(tc_core, unsigned_8);
  tcase_add_test(tc_core, unsigned_ultimate);
  tcase_add_test(tc_core, octal_1);
  tcase_add_test(tc_core, octal_long);
  tcase_add_test(tc_core, octal_short);
  tcase_add_test(tc_core, octal_4);
  tcase_add_test(tc_core, octal_5);
  tcase_add_test(tc_core, octal_6);
  tcase_add_test(tc_core, octal_7);
  tcase_add_test(tc_core, octal_8);
  tcase_add_test(tc_core, hex_1);
  tcase_add_test(tc_core, hex_2);
  tcase_add_test(tc_core, hex_3);
  tcase_add_test(tc_core, hex_4);
  tcase_add_test(tc_core, hex_5);
  tcase_add_test(tc_core, hex_6);
  tcase_add_test(tc_core, hex_7);
  tcase_add_test(tc_core, hex_8);
  tcase_add_test(tc_core, hex_12);
  tcase_add_test(tc_core, f_3);
  tcase_add_test(tc_core, f_4);
  tcase_add_test(tc_core, g_1);
  tcase_add_test(tc_core, g_2);
  tcase_add_test(tc_core, g_3);
  tcase_add_test(tc_core, g_4);
  tcase_add_test(tc_core, g_5);
  tcase_add_test(tc_core, g_6);
  tcase_add_test(tc_core, g_7);
  tcase_add_test(tc_core, g_8);
  tcase_add_test(tc_core, g_9);
  tcase_add_test(tc_core, g_10);
  tcase_add_test(tc_core, g_11);
  tcase_add_test(tc_core, g_12);
  tcase_add_test(tc_core, g_13);
  tcase_add_test(tc_core, simple_g);
  tcase_add_test(tc_core, precision_g);
  tcase_add_test(tc_core, simple_c);
  tcase_add_test(tc_core, multiple_c);
  tcase_add_test(tc_core, simple_s);
  tcase_add_test(tc_core, width_s);
  tcase_add_test(tc_core, simple_p);
  tcase_add_test(tc_core, simple_f);
  tcase_add_test(tc_core, precision_f);
  tcase_add_test(tc_core, small_number_uppercase_g);
  tcase_add_test(tc_core, large_number_uppercase_g);
  tcase_add_test(tc_core, count_written_chars_n);
  tcase_add_test(tc_core, multiple_n_specifiers);
  tcase_add_test(tc_core, char_simple);
  tcase_add_test(tc_core, char_presicion);
  tcase_add_test(tc_core, char_flags);
  tcase_add_test(tc_core, char_flags2);
  tcase_add_test(tc_core, char_many);
  tcase_add_test(tc_core, string);
  tcase_add_test(tc_core, string2);
  tcase_add_test(tc_core, string3);
  tcase_add_test(tc_core, string4);
  tcase_add_test(tc_core, null_ptr);
  tcase_add_test(tc_core, ptr);
  tcase_add_test(tc_core, ptr_width);
  tcase_add_test(tc_core, ptr_pre);
  tcase_add_test(tc_core, g_spec);
  tcase_add_test(tc_core, g1_spec);
  tcase_add_test(tc_core, g2_spec);
  tcase_add_test(tc_core, g3_spec);

  suite_add_tcase(s, tc_core);
  return s;
}
