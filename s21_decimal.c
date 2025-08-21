#include "s21_decimal.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*здесь будут вспомогательные функции для работы с decimal*/

// функция определения включен бит или нет
// посмотреть какой бит 0 или 1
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

// функция замены бита
// x - индекс, z - 0 или 1, бит для замены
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
        if (z == 0)
            decimal->bits[bit] = decimal->bits[bit] & (~(1 << x));
        else if (z == 1)
            decimal->bits[bit] = decimal->bits[bit] | (1 << x);
    }
    if (error == 1)
        ret = 2;
    return ret;
}

/* хз, честно. Просто заполняю нулями. Все 96 бит должны быть нулями */
void s21_init_decimal(s21_decimal *decimal)
{
    memset(decimal, 0, sizeof(s21_decimal));
}

void s21_init_big_decimal(s21_big_decimal *decimal)
{
    memset(decimal, 0, sizeof(s21_big_decimal));
}

/* проверяем все биты, кроме знака и масштаба
если все 0, то возвращаем 1, если нет, то вернется 0
*/
int s21_is_zero(s21_decimal *decimal)
{
    return (decimal->bits[0] == 0 && decimal->bits[1] == 0 && decimal->bits[2] == 0);
}

void s21_set_sign(s21_decimal *decimal, int sign)
{
    if (sign)
    {
        decimal->bits[3] |= S21_SIGN_BIT; // 31
    }
    else
    {
        decimal->bits[3] &= ~S21_SIGN_BIT; // инструкция
    }
}

int s21_get_sign(s21_decimal *decimal)
{
    return (decimal->bits[3] >> S21_SIGN_BIT) & 1; // инструкция
}

/* mask << S21_SCALE_SHIFT - залезаем в бит скейла через сдвиг */

void s21_set_scale(s21_decimal *decimal, int scale)
{
    int mask = 0xFF; // маска 00000000 11111111 00000000 00000000
    if (scale < 0 || scale > 28)
        scale = 0;                                  // защита от недопустимых значений
    decimal->bits[3] &= ~(mask << S21_SCALE_SHIFT); // очищаем скейл, может, тут была проблема
    decimal->bits[3] |= (scale << S21_SCALE_SHIFT);
}

int s21_get_scale(s21_decimal *decimal)
{ // инструкция
    return (decimal->bits[3] >> S21_SCALE_SHIFT) & ((1 << S21_SCALE_BITS) - 1);
    return (decimal->bits[3] >> S21_SCALE_SHIFT) & 0xFF;
}

int s21_get_exponent(s21_decimal decimal)
{
    return (decimal.bits[3] >> 16) & 0xFF;
}

/* нормальзация масштаба */
/* вспомогательное умножение
NOTE: умножение может привести к переполнению.
в случае переполнения используем деление
*/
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

/* вспомогательное деление */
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

/* сама нормализация */
int s21_normalize(s21_decimal *value_1, s21_decimal *value_2)
{
    if (!value_1 || !value_2)
        return 1;

    int flag_result = 0;
    int scale1 = s21_get_scale(value_1);
    int scale2 = s21_get_scale(value_2);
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