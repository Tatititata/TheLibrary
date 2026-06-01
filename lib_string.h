#ifndef LIB_STRING_H
#define LIB_STRING_H
#include <stdio.h>
#include <stdlib.h>
#define lib_NULL ((void *)0)
#define PLATFORM_LINUX 0
#define PLATFORM_MACOS 1
typedef long unsigned int lib_size_t;
int lib_sprintf(char *str, const char *format, ...);
int lib_sscanf(const char *str, const char *format, ...);
void *lib_memchr(const void *str, int c,
                 lib_size_t n);  // Выполняет поиск первого вхождения символа c
                                 // (беззнаковый тип) в первых n байтах строки,
                                 // на которую указывает аргумент str.
int lib_memcmp(const void *str1, const void *str2,
               lib_size_t n);  // Сравнивает первые n байтов str1 и str2.
void *lib_memcpy(void *dest, const void *str,
                 lib_size_t n);  // Копирует n символов из src в dest.
void *lib_memset(
    void *str, int c,
    lib_size_t n);  // Копирует символ c (беззнаковый тип) в первые n
                    // символов строки, на которую указывает аргумент str.
void *lib_strncat(
    char *dest, const char *src,
    lib_size_t n);  // Добавляет строку, на которую указывает src, в конец
                    // строки, на которую указывает dest, длиной до n символов.
char *lib_strchr(
    const char *str,
    int c);  // Выполняет поиск первого вхождения символа c (беззнаковый
             // тип) в строке, на которую указывает аргумент str.
int lib_strncmp(
    const char *str1, const char *str2,
    lib_size_t n);  // Сравнивает не более первых n байтов str1 и str2.
void *lib_strncpy(char *dest, const char *src,
                  lib_size_t n);  // Копирует до n символов из строки, на
                                  // которую указывает src, в dest.
lib_size_t lib_strcspn(
    const char *str1,
    const char *str2);  // Вычисляет длину начального сегмента str1, который
                        // полностью состоит из символов, не входящих в str2.
lib_size_t lib_strspn(
    const char *str1,
    const char *str2);  // Вычисляет длину начального сегмента str1,
                        // который полностью состоит из символов str2.
char *lib_strerror(
    int errnum);  // Выполняет поиск во внутреннем массиве номера ошибки errnum
                  // и возвращает указатель на строку с сообщением об ошибке.
                  // Нужно объявить макросы, содержащие массивы сообщений об
                  // ошибке для операционных систем mac и linux. Описания ошибок
                  // есть в оригинальной библиотеке. Проверка текущей ОС
                  // осуществляется с помощью директив.
lib_size_t lib_strlen(const char *str);  // Вычисляет длину строки str, не
                                         // включая завершающий нулевой символ.
char *lib_strpbrk(
    const char *str,
    const char *pattern);  // Находит первый символ в строке str1, который
                           // соответствует любому символу, указанному в str2.
char *lib_strrchr(
    const char *str,
    int c);  // Выполняет поиск последнего вхождения символа c (беззнаковый тип)
             // в строке, на которую указывает аргумент str.
char *lib_strstr(
    const char *str,
    const char *pattern);  // Находит первое вхождение всей строки needle
                           // (не включая завершающий нулевой символ),
                           // которая появляется в строке haystack.
char *lib_strtok(char *str, const char *delim);  // Разбивает строку str на ряд
                                                 // токенов, разделенных delim.
int lib_strcmp(const char *str1, const char *str2);
char *lib_strcpy(char *dest, const char *src);
int lib_strtoi(const char *str);
short lib_strtos(const char *str);
long lib_strtol(const char *str);
void *lib_insert(const char *src, const char *str, lib_size_t start_idx);
void *lib_to_upper(const char *str);
void *lib_to_lower(const char *str);
char *lib_strcat(char *dest, const char *src);
void *lib_trim(const char *src, const char *trim_chars);
int lib_is_digit(char c);
void set_platform(int platform);

#endif