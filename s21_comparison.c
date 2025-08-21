#include "s21_decimal.h"

/* здесь будет реализация функций сравнения чисел */

/* возвращаемые
- 0 — FALSE;
- 1 — TRUE.

*/

/* вспомогательная ф-ция. сравниваем только! мантиссу (не смотрим на знак и масштаб) */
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

int s21_is_less(s21_decimal value_1, s21_decimal value_2)
{
    int sign1 = s21_get_sign(&value_1);
    int sign2 = s21_get_sign(&value_2);
    int result = 0;

    s21_decimal tmp_val_1 = value_1;
    s21_decimal tmp_val_2 = value_2;

    int normalized_scale = s21_normalize(&tmp_val_1, &tmp_val_1);
    if (normalized_scale == 0)
    { // для наглядности не пишу через !
        if (sign1 != sign2)
        {
            result = sign1;
        }
        else
        {
            int cmp = s21_compare(tmp_val_1, tmp_val_2);
            result = (!sign1) ? (cmp == -1) : (cmp == 1);
        }
    }
    return result;
}

int s21_is_equal(s21_decimal value_1, s21_decimal value_2)
{
    int result = 0;

    int sign1 = s21_get_sign(&value_1);
    int sign2 = s21_get_sign(&value_2);
    // если знаки разные, то числа точно не равны, помним, что 0 бывает отриц и положит
    if (sign1 != sign2)
    {
        result = s21_is_zero(&value_1) && s21_is_zero(&value_2);
    }
    else
    { // проверяем мантиссу и масштаб (теперь нормализуем), если знаки одинаковые
        s21_decimal tmp_val_1 = value_1;
        s21_decimal tmp_val_2 = value_2;

        if (s21_normalize(&tmp_val_1, &tmp_val_2) == 0)
        {
            result = (s21_compare(tmp_val_1, tmp_val_2) == 0);
        }
    }
    return result;
}

int s21_is_greater(s21_decimal value_1, s21_decimal value_2)
{
    return !s21_is_less(value_1, value_2) && !s21_is_equal(value_1, value_2);
}

int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2)
{
    return s21_is_greater(value_1, value_2) || s21_is_equal(value_1, value_2);
}

int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2)
{
    return s21_is_less(value_1, value_2) || s21_is_equal(value_1, value_2);
}

int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2)
{
    return !s21_is_equal(value_1, value_2);
}
