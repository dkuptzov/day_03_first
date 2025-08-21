#ifndef S21_DECIMAL_H
#define S21_DECIMAL_H

#include <stdio.h>
#include <stdint.h>

/*
Decimal представляет десятичные числа в диапазоне
от положительных 79,228,162,514,264,337,593,543,950,335
до отрицательных 79,228,162,514,264,337,593,543,950,335.

((от -2^96 до 2^96) / 10^(от 0 до 28)), где -(2^96-1)
Значение Decimal по умолчанию равно 0.
*/
#define MAXVALUE 79228162514264337593543950335.0
#define MINVALUE -79228162514264337593543950335.0

#define TRUE 1
#define FALSE 0

typedef struct
{
  unsigned int bits[4];
} s21_decimal;

typedef struct
{
  unsigned int bits[6]; // 6 или 7
} s21_big_decimal;

enum
{
  S21_SIGN_BIT = 31,
  S21_SCALE_SHIFT = 16,
  S21_SCALE_BITS = 8
};

/*
bits[0], bits[1], и bits[2] содержат младшие, средние и старшие 32 бита 96-разрядного целого числа соответственно.
bits[3] содержит коэффициент масштабирования и знак и состоит из следующих частей:
Биты от 0 до 15, младшее слово, не используются и должны быть равны нулю.
Биты с 16 по 23 должны содержать показатель степени от 0 до 28, который указывает степень 10 для разделения целого числа.
Биты с 24 по 30 не используются и должны быть равны нулю.
Бит 31 содержит знак; 0 означает положительный, а 1 означает отрицательный.
*/

// decimal

// вспомогательные функции
int s21_get_bit(s21_decimal *decimal, int x);
int s21_get_bit_2(s21_decimal *decimal, int bit, int x);
int s21_set_bit(s21_decimal *decimal, int x, int z);
void print_binary(unsigned int num);

/* Инициализация decimal нулями */
void s21_init_decimal(s21_decimal *decimal);
void s21_init_big_decimal(s21_big_decimal *decimal);

/* Знак
Знак хранится в 31-м бите. 1 - отрицательный, 0 - положительный.
Устанавливаем и получаем знак */
void s21_set_sign(s21_decimal *decimal, int sign);
int s21_get_sign(s21_decimal *decimal);

/* Масштаб bits[3] c 16 по 23
Коэффициент масштабирования неявно равен числу 10,
возведенному в степень в диапазоне от 0 до 28.
Масштаб - степень 10, на которую нужно поделить целое число, чтобы получить дробную часть.
Устанавливаем и получаем знак*/
void s21_set_scale(s21_decimal *decimal, int scale);
int s21_get_scale(s21_decimal *decimal);

/*Проверяем, нулевый ли весь децимал (знак и масштаб из bits[3] не проверяем)
Может пригодиться для деления*/
int s21_is_zero(s21_decimal *decimal);

/* Нормализация для случаев, когда у чисел разные масштабы (скейлы) */
int s21_mul_10(s21_decimal *value);
int s21_div_10(s21_decimal *value, uint32_t *remainder);
int s21_div_10_big(s21_big_decimal *value, uint32_t *remainder);
int s21_normalize(s21_decimal *value_1, s21_decimal *value_2);

/***********************************************************/
// TO DO:
// arithmetic
int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_add_or_sub(s21_decimal *decimal, s21_decimal *decimal2, s21_decimal *result, short add_or_sub);
int s21_only_add(s21_decimal decimal, s21_decimal decimal2, s21_decimal *result);
int s21_only_sub(s21_decimal decimal, s21_decimal decimal2, s21_decimal *result);

// TO DO:
// comparison
int s21_is_less(s21_decimal, s21_decimal);
int s21_is_less_or_equal(s21_decimal, s21_decimal);
int s21_is_greater(s21_decimal, s21_decimal);
int s21_is_greater_or_equal(s21_decimal, s21_decimal);
int s21_is_equal(s21_decimal, s21_decimal);
int s21_is_not_equal(s21_decimal, s21_decimal);

int s21_compare(s21_decimal value_1, s21_decimal value_2);

// TO DO:
// conversion
int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);

// TO DO:
// other
int s21_floor(s21_decimal value, s21_decimal *result);
int s21_round(s21_decimal value, s21_decimal *result);
int s21_truncate(s21_decimal value, s21_decimal *result);
int s21_negate(s21_decimal value, s21_decimal *result);

#endif // S21_DECIMAL_H