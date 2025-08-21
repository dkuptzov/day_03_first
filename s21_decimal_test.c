#include "s21_decimal.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/*
typedef struct
{
  unsigned int bits[4];
} s21_decimal;

enum
{
  S21_SIGN_BIT = 31,
  S21_SCALE_SHIFT = 16,
  S21_SCALE_BITS = 8
};
*/
void print_binary(unsigned int num)
{
  for (int i = 31; i >= 0; i--)
  {
    printf("%d", (num >> i) & 1);
  }
  printf("\n");
}
/*
void s21_init_decimal(s21_decimal *decimal)
{
  memset(decimal, 0, sizeof(s21_decimal));
}
void s21_init_big_decimal(s21_big_decimal *decimal)
{
  memset(decimal, 0, sizeof(s21_big_decimal));
}
*/
s21_decimal s21_init_decimal_2(unsigned int bits0, unsigned int bits1,
                               unsigned int bits2, unsigned int bits3)
{
  s21_decimal decimal;
  decimal.bits[0] = bits0;
  decimal.bits[1] = bits1;
  decimal.bits[2] = bits2;
  decimal.bits[3] = bits3;

  return decimal;
}

// не мое
/* нормальзация масштаба */
/* вспомогательное умножение
NOTE: умножение может привести к переполнению.
в случае переполнения используем деление
*/

// здесь возмжно не надо указатель передавать?
/*
int s21_get_sign(s21_decimal *decimal)
{
  return (decimal->bits[3] >> S21_SIGN_BIT) & 1; // инструкция
}

void s21_set_sign(s21_decimal *decimal, int sign)
{
  if (sign)
  {
    decimal->bits[3] |= (1 << S21_SIGN_BIT); // 31
  }
  else
  {
    decimal->bits[3] &= ~(1 << S21_SIGN_BIT); // инструкция
  }
}
*/
/*
int s21_mul_10(s21_decimal *value)
{
  if (!value)
    return 1;

  int flag_overflow = 0; // ну понятно)
  uint64_t carry = 0;

  // Умножаем каждое 32-битное слово на 10 с переносом
  for (int i = 0; i < 3; i++)
  {
    uint64_t result = (uint64_t)value->bits[i] * 10 + carry;
    value->bits[i] = (uint32_t)(result & 0xFFFFFFFF);
    carry = result >> 32;
  }

  // тут тоже понятно: проверка переполнения
  if (carry != 0)
    flag_overflow = 1;

  return flag_overflow;
}
*/
/* вспомогательное деление */
/*
int s21_div_10(s21_decimal *value, uint32_t *remainder)
{
  if (!value)
    return 1;

  uint64_t result = 0;
  *remainder = 0;

  for (int i = 2; i >= 0; i--)
  {
    result = ((uint64_t)(*remainder) << 32) | value->bits[i];
    value->bits[i] = (uint32_t)(result / 10); // делим
    *remainder = (uint32_t)(result % 10);     // забираем остаток
  }

  return 0; // успешно завершили ф-цию, просто записали в памяти напрямую, поэтому 0
}
*/
/* вспомогательное деление */
int s21_div_10_big(s21_big_decimal *value, uint32_t *remainder)
{
  if (!value)
    return 1;

  uint64_t result = 0;
  *remainder = 0;

  for (int i = 3; i >= 0; i--)
  {
    result = ((uint64_t)(*remainder) << 32) | value->bits[i];
    value->bits[i] = (uint32_t)(result / 10); // делим
    *remainder = (uint32_t)(result % 10);     // забираем остаток
  }

  return 0; // успешно завершили ф-цию, просто записали в памяти напрямую, поэтому 0
}

/* сама нормализация */
/*
int s21_normalize(s21_decimal *value_1, s21_decimal *value_2)
{
  if (!value_1 || !value_2)
    return 1;

  int flag_result = 0;
  int scale1 = s21_get_scale(value_1);
  int scale2 = s21_get_scale(value_2);
  // printf("Scale: %d %d\n", scale1, scale2);
  int scale_diff = scale1 - scale2;

  if (scale_diff != 0)
  {
    s21_decimal *smaller = scale_diff < 0 ? value_1 : value_2;
    s21_decimal *larger = scale_diff < 0 ? value_2 : value_1;
    int steps = abs(scale_diff);
    int flag_bigger = 0; // 0 увеличили масштаб без переполнения

    // пробуем увеличить масштаб меньшего числа
    for (int i = 0; i < steps && !flag_bigger; i++)
    {
      if (s21_mul_10(smaller))
      { // если переполнение, не получилось увеличить меньшее
        flag_bigger = 1;
      }
      else
      {
        s21_set_scale(smaller, s21_get_scale(smaller) + 1);
      }
    }

    // исправил
    // if (!flag_bigger)
    if (flag_bigger)
    { // будем уменьшать большое
      uint32_t remainder = 0;
      for (int i = 0; i < steps; i++)
      {
        if (s21_div_10(larger, &remainder))
        {
          flag_result = 1; // тут обрабатываем ошибку деления
          break;
        }
        s21_set_scale(larger, s21_get_scale(larger) - 1);
      }
    }
  }
  return flag_result; // 0 ок 1 фейл
}
// не мое
*/

// функция определения включен бит или нет
// посмотреть какой бит 0 или 1
/*
int s21_get_bit(s21_decimal *decimal, int x)
{
  short error = 0, bit = 0, ret = 0;
  if (x > 128 || x < 0)
    error = 1;
  else
  {
    if (x < 32)
      bit = 0;
    else if (x < 64)
      bit = 1;
    else
      bit = 2;
    x -= (32 * bit);
  }
  if ((error == 0) && ((*decimal).bits[bit] & (1 << x)))
    ret = 1;
  if (error == 1)
    ret = 2;
  return ret;
}
*/

int s21_get_bit_2(s21_decimal *decimal, int bit, int x)
{
  short error = 0, ret = 0;
  if (x > 32 || x < 0)
    error = 1;
  if ((error == 0) && ((*decimal).bits[bit] & (1 << x)))
    ret = 1;
  else if (error == 1)
    ret = 2;
  return ret;
}

// не моя функция получения скейла
/*
int s21_get_scale(s21_decimal *decimal)
{ // инструкция
  return ((decimal->bits[3] >> 16) & 0xFF);
}

// не моя функция изменения скейла
void s21_set_scale(s21_decimal *decimal, int scale)
{
  int mask = 0xFF; // маска 00000000 11111111 00000000 00000000
  if (scale < 0 || scale > 28)
    scale = 0;                                    // защита от недопустимых значений
  decimal->bits[3] &= ~(mask << S21_SCALE_SHIFT); // очищаем скейл, может, тут была проблема
  decimal->bits[3] |= (scale << S21_SCALE_SHIFT);
}
*/
// функция замены бита
// x - индекс, z - 0 или 1, бит для замены
/*
int s21_set_bit(s21_decimal *decimal, int x, int z)
{
  short error = 0, bit = 0, ret = 0;
  if (x > 95 || x < 0)
    error = 1;
  else
  {
    if (x < 32)
      bit = 0;
    else if (x < 64)
      bit = 1;
    else
      bit = 2;
    x -= (32 * bit);
  }
  if (error == 0)
  {
    // printf("%d", z);
    if (z == 0)
      decimal->bits[bit] = decimal->bits[bit] & (~(1 << x));
    else if (z == 1)
      decimal->bits[bit] = decimal->bits[bit] | (1 << x);
  }
  if (error == 1)
    ret = 2;
  return ret;
}
*/
int s21_set_bit_2(s21_decimal *decimal, int bit, int x, int z)
{
  short error = 0, ret = 0;
  if (x > 32 || x < 0)
    error = 1;
  if (error == 0)
  {
    if (z == 0)
      decimal->bits[bit] = decimal->bits[bit] & (~(1 << x));
    else if (z == 1)
      decimal->bits[bit] = decimal->bits[bit] | (1 << x);
  }
  else if (error == 1)
    ret = 2;
  return ret;
}

// нормализация
/*
int s21_normal(s21_decimal *decimal, s21_decimal *decimal2)
{
  int scale_1 = s21_get_scale(decimal);
  int scale_2 = s21_get_scale(decimal2);
  printf("norma: %d %d\n", scale_1, scale_2);
  if (scale_1 > scale_2)
  {
    int degree_2 = 0;
    int degree_10 = scale_1 - scale_2;
    while (degree_10 != 0)
    {
      while (pow(2, degree_2) < pow(10, degree_10))
        degree_2++;
      degree_2--;
      decimal2->bits[0] = decimal2->bits[0] >> degree_2;
      decimal2->bits[1] = decimal2->bits[1] >> degree_2;
      decimal2->bits[2] = decimal2->bits[2] >> degree_2;
      printf("\nRET3: %u\n", decimal2->bits[0]);
      // потом удалить
      degree_10 = 0;
    }
  }
  return 0;
}
*/
/*
// доп функция для выбора складывать или вычитать
// add_or_sub = 1 сложение
// add_or_sub = 0 вычитание
int s21_add_or_sub(s21_decimal *decimal, s21_decimal *decimal2, s21_decimal *result, short add_or_sub)
{
  // возват 1 - сложение, 0 - вычитание, 10 - вычитание и изменить что из чего вычитаем
  int res = 0;
  int norm = s21_normalize(decimal, decimal2);
  printf("UNUSED norm %d\n", norm);
  int sign_1 = s21_get_sign(decimal);
  int sign_2 = s21_get_sign(decimal2);
  // compare = 1, decimal > decimal2
  int compare = s21_compare(*decimal, *decimal2);
  // (+  + = +) (+ - = -) || (- + != -) (- - != +)
  if ((add_or_sub == 1 && sign_1 == sign_2) || (add_or_sub == 0 && sign_1 != sign_2))
  {
    result->bits[3] = decimal->bits[3];
    res = s21_only_add(*decimal, *decimal2, result);
  }
  else if (compare == -1 && add_or_sub == 0 && sign_1 == 0 && sign_2 == 0)
  {
    s21_set_sign(decimal2, 1);
    res = s21_only_sub(*decimal2, *decimal, result);
  }
  else if (compare == -1)
    res = s21_only_sub(*decimal2, *decimal, result);
  else
    res = s21_only_sub(*decimal, *decimal2, result);
  return res;
}
*/
/*
// сложение
int s21_add(s21_decimal decimal, s21_decimal decimal2, s21_decimal *result)
{
  int res = s21_add_or_sub(&decimal, &decimal2, result, 1);
  return res;
}
// вычитание
int s21_sub(s21_decimal decimal, s21_decimal decimal2, s21_decimal *result)
{
  int res = s21_add_or_sub(&decimal, &decimal2, result, 0);
  return res;
}
*/
/*
// функция сложения двух decimal
int s21_only_add(s21_decimal decimal, s21_decimal decimal2, s21_decimal *result)
{
  short memory = 0;
  for (int i = 0; i < 96; i++)
  {
    int bit_1 = s21_get_bit(&decimal, i);
    int bit_2 = s21_get_bit(&decimal2, i);
    if ((i == 95 && memory == 1 && (bit_1 == 1 || bit_2 == 1)) || (i == 95 && bit_1 == 1 && bit_2 == 1))
    {
      int scale = s21_get_scale(&decimal);
      // что делать если > 28?
      if (scale < 28)
        s21_set_scale(result, scale + 1);
      int z = (bit_1 == 1 && bit_2 == 1) ? 1 : 0;
      s21_set_bit(result, i, z);
      s21_big_decimal big_decimal;
      s21_init_big_decimal(&big_decimal);
      big_decimal.bits[0] = result->bits[0];
      big_decimal.bits[1] = result->bits[1];
      big_decimal.bits[2] = result->bits[2];
      big_decimal.bits[3] = 1;
      uint32_t remainder;
      s21_div_10_big(&big_decimal, &remainder);
      result->bits[0] = big_decimal.bits[0];
      result->bits[1] = big_decimal.bits[1];
      result->bits[2] = big_decimal.bits[2];
    }
    else if (memory == 0 && bit_1 == 0 && bit_2 == 0)
      s21_set_bit(result, i, 0);
    else if (memory == 0 && bit_1 == 1 && bit_2 == 1)
    {
      s21_set_bit(result, i, 0);
      memory = 1;
    }
    else if (memory == 0 && (bit_1 == 1 || bit_2 == 1))
      s21_set_bit(result, i, 1);
    else if (memory == 1 && bit_1 == 0 && bit_2 == 0)
    {
      s21_set_bit(result, i, 1);
      memory = 0;
    }
    else if (memory == 1 && bit_1 == 1 && bit_2 == 1)
      s21_set_bit(result, i, 1);
    else if (memory == 1 && (bit_1 == 1 || bit_2 == 1))
      s21_set_bit(result, i, 0);
  }
  return 0;
}

// функция вычитания двух decimal
int s21_only_sub(s21_decimal decimal, s21_decimal decimal2, s21_decimal *result)
{
  int compare = s21_compare(decimal, decimal2);
  if (compare == 1 && s21_get_sign(&decimal) == 0 && s21_get_sign(&decimal2) == 0)
    ;
  short memory = 0;
  for (int i = 0; i < 96; ++i)
  {
    int bit_1 = s21_get_bit(&decimal, i);
    int bit_2 = s21_get_bit(&decimal2, i);
    if (memory == 0)
    {
      if (bit_1 == 1 && bit_2 == 1)
        s21_set_bit(result, i, 0);
      else if (bit_1 == 0 && bit_2 == 1)
      {
        s21_set_bit(result, i, 1);
        memory = 1;
      }
      else if (bit_1 == 1)
        s21_set_bit(result, i, 1);
    }
    else if (memory == 1)
    {
      if (bit_1 == 0 && bit_2 == 0)
        s21_set_bit(result, i, 1);
      else if (bit_1 == 1 && bit_2 == 0)
      {
        s21_set_bit(result, i, 0);
        memory = 0;
      }
      else if (bit_1 == 1)
        s21_set_bit(result, i, 1);
    }
  }
  return 0;
}
*/
/*
// не моя функция, одолжил из s21_comparison.c
int s21_compare(s21_decimal value_1, s21_decimal value_2)
{
  int flag = 0; // биты равны
  for (int i = 2; i >= 0; i--)
  { // cравниваем от старших битов к младшим, поэтому задом наперед
    if (value_1.bits[i] > value_2.bits[i])
    {
      flag = 1;
      break;
    }
    else if (value_1.bits[i] < value_2.bits[i])
    {
      flag = -1;
      break;
    }
  }
  return flag;
}
*/
// функция деления decimal на decimal
// надо сдвинуть делитель до самой старшой 1 делимого
// вычесть. смогли вычесть 1, нет 0
// сдвигаем делитель на 1 и повторяем
// 100010 100010 100010  | 101000  101000  101000
// 1000    1000    1000  | 1000     1000     1000
// 1       10      100   |   1       10      101
// остаток
// умножаем на 1010 (10 в десятичной) и увеличиваем скейл
// остаток 10 * 1010 = 100 < 1000 (делитель) * 1010 = 1000 / 1000 = 1
// 100 (результат в примере выше) + 1 = 101
// int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result)

// конвертеры float обрабатывем 7 цифр в сумме до и после запятой
// float в строку потом преобразовать строку потом int
// printf sscanf

// функция деления на 2
//
// int s21_div_2(s21_decimal value_1, s21_decimal value_2, s21_decimal *result)
int s21_div_2(s21_decimal value_1, s21_decimal value_2)
{
  // count = -1 так как когда делитель станет больше count также увеличится на 1
  // а нам нужен ближайший случай
  int memory = 0, count = -1;
  // сдвиг делителя на 1 пока делитель меньше делимого
  // считаем сколько раз надо сдвинуть - count
  while (s21_compare(value_1, value_2) == 1)
  {
    // index = 31 63 95 все крайние индексы
    int index = 31;
    for (int i = 0; i < 3; ++i)
    {
      // если 95 индекс = 0 то пока выходим из цикла
      if (s21_get_bit(&value_2, 95))
        break;
      int get_bit = s21_get_bit(&value_2, index);
      value_2.bits[i] = (value_2.bits[i] << 1);
      if (get_bit && memory == 0)
        memory = 1;
      else if (!get_bit && memory == 1)
      {
        s21_set_bit(&value_2, index + 1, 1);
        memory = 0;
      }
      else if (get_bit && memory == 1)
        s21_set_bit(&value_2, index + 1, 1);
      index += 32;
    }
    count++;
  }
  // 50 минута продолжение
  // но он делает очень на маленьких числах и пока непонятно как быть если все биты используются
  // тут он делает подсчет числа с остатком
  printf("count: %d\n", count);
  return 0;
}
/*
//функция для подсчета суммы позиций самых старших 1
//чтобы понять будет переполнение при умножении или нет
int s21_check_mul(s21_decimal value_1, s21_decimal value_2)
{
  int res = 0, bit_1_ready = 0, bit_2_ready = 0, bit_1 = 0, bit_2 = 0;
  for (int i = 0; i < 96; ++i)
  {
    bit_1 = s21_get_bit(&value_1, i);
    bit_2 = s21_get_bit(&value_2, i);
    if (bit_1 == 1 && bit_1_ready == 0)
    {
      res += i;
      bit_1_ready = 1;
    }
    if (bit_2 == 1 && bit_2_ready == 0)
    {
      res += i;
      bit_2_ready = 1;
    }
  }
  return res;
}
*/
int s21_old_bit(s21_decimal decimal)
{
  int position, bit = 0;
  for (int j = 2; j >= 0; j--)
  {
    for (int i = 31; i >= 0; i--)
    {
      bit = s21_get_bit_2(&decimal, j, i);
      if (bit == 1)
      {
        position = (j == 0) ? i : j * i;
        break;
      }
    }
    if (bit == 1)
      break;
  }
  return position;
}

// функция деления decimal на decimal
// надо сдвинуть делитель до самой старшой 1 делимого
// вычесть. смогли вычесть 1, нет 0
// сдвигаем делитель на 1 и повторяем
// 100010 100010 100010  | 101000  101000  101000
// 1000    1000    1000  | 1000     1000     1000
// 1       10      100   |   1       10      101
// остаток
// умножаем на 1010 (10 в десятичной) и увеличиваем скейл
// остаток 10 * 1010 = 100 < 1000 (делитель) * 1010 = 1000 / 1000 = 1
// 100 (результат в примере выше) + 1 = 101
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result)
{
  int bit_1 = s21_old_bit(value_1);
  int bit_2 = s21_old_bit(value_2);
  int diff_bit = bit_1 - bit_2, index = 0;
  char mass[diff_bit];
  printf("1\n");
  print_binary(value_1.bits[0]);
  print_binary(value_2.bits[0]);
  while (bit_1 - bit_2 != 0)
  {
    value_2.bits[0] = (value_2.bits[0] << 1);
    value_2.bits[1] = (value_2.bits[1] << 1);
    value_2.bits[2] = (value_2.bits[2] << 1);
    bit_2++;
  }
  printf("2\n");
  print_binary(value_1.bits[0]);
  print_binary(value_2.bits[0]);
  while (diff_bit != 0)
  {
    diff_bit--;
    if (s21_compare(value_2, value_1) == 1)
    {
      mass[index] = '0';
    }
    else
    {
      s21_only_sub(value_1, value_2, result);
      printf("21\n");
      print_binary(result->bits[0]);
      mass[index] = '1';
      value_1.bits[0] = result->bits[0];
      value_1.bits[1] = result->bits[1];
      value_1.bits[2] = result->bits[2];
      s21_init_decimal(result);
    }
    value_2.bits[0] = (value_2.bits[0] >> 1);
    value_2.bits[1] = (value_2.bits[1] >> 1);
    value_2.bits[2] = (value_2.bits[2] >> 1);
    printf("3\n");
    print_binary(value_1.bits[0]);
    print_binary(value_2.bits[0]);
  }
  printf("4\n");
  print_binary(value_1.bits[0]);
  print_binary(value_2.bits[0]);
  return 0;
}

/*
// функция умножения
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result)
{
  // првоерка будет переполнение или нет
  int find_big = 0;
  s21_decimal temp_1, temp_2, temp_3, temp_4;
  for (int j = 0; j < 3; j++)
  {
    for (int i = 0; i < 32; i++)
    {
      if (s21_get_bit_2(&value_2, j, i))
      {
        printf("JI: %d %d\n", j, i);
        s21_init_decimal(&temp_1);
        s21_init_decimal(&temp_2);
        s21_init_decimal(&temp_3);
        s21_init_decimal(&temp_4);
        if (j == 0)
        {
          temp_1.bits[0] = (value_1.bits[0] << i);
          temp_1.bits[1] = (value_1.bits[1] << i);
          temp_1.bits[2] = (value_1.bits[2] << i);
          if (i != 0)
          {
            temp_2.bits[1] = (value_1.bits[0] >> (32 - i));
            temp_2.bits[2] = (value_1.bits[1] >> (32 - i));
            temp_4.bits[0] = (value_1.bits[2] >> (32 - i));
          }
        }
        else if (j == 1)
        {
          temp_1.bits[1] = (value_1.bits[0] << i);
          temp_1.bits[2] = (value_1.bits[1] << i);
          temp_3.bits[0] = (value_1.bits[2] << i);
          if (i != 0)
          {
            temp_2.bits[2] = (value_1.bits[0] >> (32 - i));
            temp_4.bits[0] = (value_1.bits[1] >> (32 - i));
            temp_4.bits[1] = (value_1.bits[2] >> (32 - i));
          }
        }
        else if (j == 2)
        {
          temp_1.bits[2] = (value_1.bits[0] << i);
          temp_3.bits[0] = (value_1.bits[1] << i);
          temp_3.bits[1] = (value_1.bits[2] << i);
          if (i != 0)
          {
            temp_4.bits[0] = (value_1.bits[0] >> (32 - i));
            temp_4.bits[1] = (value_1.bits[1] >> (32 - i));
            temp_4.bits[2] = (value_1.bits[2] >> (32 - i));
          }
        }
        s21_decimal temp_result, temp_result_2, temp_result_big;
        s21_init_decimal(&temp_result);
        s21_init_decimal(&temp_result_2);
        s21_init_decimal(&temp_result_big);
        temp_result.bits[0] = result->bits[0];
        temp_result.bits[1] = result->bits[1];
        temp_result.bits[2] = result->bits[2];
        int x1 = s21_only_add(temp_1, temp_2, &temp_result_2);
        int x2 = s21_only_add(temp_3, temp_4, &temp_result_big);
        int x3 = s21_only_add(temp_result, temp_result_2, result);
        uint32_t remainder = 0;
        for (int i = 0; i < 4; i++)
        {
          printf("temp_result_big 1 %d: ", i);
          print_binary(result->bits[i]);
        }
        int x4 = s21_div_10(result, &remainder);
        printf("UNUSED x1 x2 x3 x4: %d %d %d %d\n", x1, x2, x3, x4);
        for (int i = 0; i < 4; i++)
        {
          printf("temp_result_big 2 %d: ", i);
          print_binary(result->bits[i]);
        }
        for (int i = 95; i >= 0; i--)
        {
          find_big = s21_get_bit(&temp_result_big, i);
          if (find_big)
          {
            find_big = i;
            break;
          }
        }
        printf("BIG %d\n", find_big);
      }
    }
  }
  return 0;
}
*/
int main()
{
  s21_decimal value_1, value_2, result;
  s21_init_decimal(&value_1);
  s21_init_decimal(&value_2);
  s21_init_decimal(&result);
  value_1.bits[0] = 0b00000000000000000000000000010001; // 17
  value_1.bits[1] = 0b00000000000000000000000000000000;
  value_1.bits[2] = 0b00000000000000000000000000000000;
  value_2.bits[0] = 0b00000000000000000000000000000100; // 4
  value_2.bits[1] = 0b00000000000000000000000000000000;
  value_2.bits[2] = 0b00000000000000000000000000000000;
  s21_div(value_1, value_2, &result);
  // 4294967301
  // 4294967297
  s21_mul(value_1, value_2, &result);
  // s21_set_scale(&value_1, 2);
  // s21_set_sign(&value_1, 1);
  // s21_set_sign(&value_1, 0);
  // s21_set_sign(&value_2, 1);
  // s21_set_scale(&value_1, 27);
  // s21_set_scale(&value_2, 2);
  for (int i = 0; i < 4; i++)
  {
    printf("Block value_1 %d: ", i);
    print_binary(value_1.bits[i]);
  }
  for (int i = 0; i < 4; i++)
  {
    printf("Block value_2 %d: ", i);
    print_binary(value_2.bits[i]);
  }
  for (int i = 0; i < 4; i++)
  {
    printf("Block value_3 %d: ", i);
    print_binary(result.bits[i]);
  }
  // s21_decimal value_2 = s21_init_decimal(0b00000000000000000000101110111111, 0b00000000000000000000000000000000, 0b00000000000000000000000000000000, 0b00000000000000000000000000000000);
  //  s21_decimal value_1 = s21_init_decimal_2(3039, 0x0, 3039, 0x1);
  //  s21_decimal value_2 = s21_init_decimal_2(0x2, 0x0, 0x0, 0x0);
  //  s21_decimal result = s21_init_decimal_2(0x0, 0x0, 0x0, 0x0);

  s21_decimal value_11;
  s21_init_decimal(&value_11);

  value_11.bits[0] = 0x1;
  value_11.bits[1] = 0x1;
  value_11.bits[2] = 0x1;
  value_11.bits[3] = 0x1;
  value_11.bits[3] <<= 1;
  //  value_11.bits[3] = (value_11.bits[3] << 1);
  // int ret0 = s21_set_bit(&value_1, 30, 1);
  // printf("RET: %d\n", value_1.bits[0]);
  // int ret1 = s21_set_bit(&value_1, 0, 0);
  // int ret2 = s21_get_bit(&value_1, 1);
  // printf("RET: %d %d %d %d\n", ret0, ret1, ret2, value_1.bits[0]);

  // перед сложение надо проверить знак
  // printf("sign %d\n", s21_get_sign(&value_1));
  // int ret3 = s21_mul(value_1, value_2, &result);
  // printf("\nRET3: %d %d\n", ret3, result.bits[0]);
  // for (int i = 0; i < 4; i++)
  //{
  //  printf("Block result %d: ", i);
  //  print_binary(result.bits[i]);
  //}
  // printf("\n");

  printf("------------------------------------------\n");
  s21_decimal temp1 = s21_init_decimal_2(0b11111111111111111111111111111111,
                                         0b00000000000001000000000000000000,
                                         0b00000000000000000000000000000000,
                                         0b00000000000000000000000000000000);
  s21_decimal temp2 = s21_init_decimal_2(0b00000000000000000000000000000000,
                                         0b00000000000000000000000000000000,
                                         0b00000000000000000000000000000000,
                                         0b00000000000000000000000000000000);
  s21_decimal temp3 = s21_init_decimal_2(0b00000000000000000000000000000000,
                                         0b00000000000000000000000000000000,
                                         0b00000000000000000000000000000000,
                                         0b00000000000000000000000000000000);
  s21_decimal res = s21_init_decimal_2(0b00000000000000000000000000000000,
                                       0b00000000000000000000000000000000,
                                       0b00000000000000000000000000000000,
                                       0b00000000000000000000000000000000);
  temp2.bits[0] = (temp1.bits[0] << 1);
  temp2.bits[1] = (temp1.bits[1] << 1);
  temp2.bits[2] = (temp1.bits[2] << 1);
  temp3.bits[1] = (temp1.bits[0] >> 31);
  temp3.bits[2] = (temp1.bits[1] >> 31);
  // temp2.bits[2] = (temp1.bits[2] << 1);
  int x1 = s21_only_add(temp2, temp3, &res);
  printf("UNUSED x1: %d\n", x1);
  // s21_init_decimal(&temp2);
  // s21_init_decimal(&temp3);
  for (int i = 0; i < 4; i++)
  {
    printf("TEST1 %d: ", i);
    print_binary(res.bits[i]);
  }
  printf("------------------------------------------");
  // printf("\nRET311111111: %u\n", value_1.bits[0]);
  // printf("\nRET3: %u\n", value_2.bits[0]);
  //  int ret4 = s21_sub(value_1, value_2, &result);
  //  printf("\nRET3: %d %u\n", ret4, result.bits[0]);
  //  int ret5 = s21_div(value_1, value_2);
  //  printf("\nRET5: %d %u\n", ret5, result.bits[0]);
  // int ret6 = s21_mul(value_1, value_2, &result);
  // printf("\nRET5: %d %u\n", ret6, result.bits[0]);
}
// 19 / 2 = 9 / 2 = 4 / 2 = 2 / 2 = 1 / 2
// 10011
// 2 / 2 =
