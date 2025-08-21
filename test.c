#include <stdio.h>
#include <string.h>

typedef struct
{
    unsigned int bits[4];
} s21_decimal;

void print_binary(unsigned int num)
{
    for (int i = 31; i >= 0; i--)
    {
        printf("%d", (num >> i) & 1);
    }
    printf("\n");
}

void print_all_blocks(s21_decimal *dec)
{
    for (int i = 0; i < 4; i++)
    {
        printf("Block %d: ", i);
        print_binary(dec->bits[i]);
    }
}

int main()
{
    s21_decimal value_11;
    memset(&value_11, 0, sizeof(value_11));

    value_11.bits[0] = 0x1;
    value_11.bits[1] = 0x1;
    value_11.bits[2] = 0x1;
    value_11.bits[3] = 0x1;

    printf("Before shift:\n");
    print_all_blocks(&value_11);

    // Пробуем сдвинуть разные блоки
    // value_11.bits[2] = (value_11.bits[2] << 1); // Сдвигаем третий блок
    value_11.bits[3] = (value_11.bits[3] << 1); // Сдвигаем четвёртый блок

    printf("After shift:\n");
    print_all_blocks(&value_11);

    return 0;
}