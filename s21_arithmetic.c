#include "s21_decimal.h"

/* здесь будет реализация арифметических функций */

// int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
// int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
// int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

int s21_add(s21_decimal decimal, s21_decimal decimal2, s21_decimal *result)
{
    int res = s21_add_or_sub(&decimal, &decimal2, result, 1);
    return res;
}

int s21_sub(s21_decimal decimal, s21_decimal decimal2, s21_decimal *result)
{
    int res = s21_add_or_sub(&decimal, &decimal2, result, 0);
    return res;
}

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