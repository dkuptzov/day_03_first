## Общее о decimal

Decimal - большое число, состоит из 4-х int'ов.

Представление decimal

[          ][         ][         ][         ]
    15-0       95-64      63-32       31-0

Что можно посмотреть:
0. https://www.youtube.com/watch?v=kJU4JOLa8l0&t=3s
1. https://stepik.org/lesson/1191265/step/1?unit=1204235
2. https://www.youtube.com/watch?v=HQwTNQzApuc&t=67s 

### Битовые операции

#### Сдвиги

1. Влево
2. Вправо

#### Побитовые операции

1. NOT ~
2. AND &
3. OR |
4. XOR ^

#### Битовые маски

Применять в define.
Использовать конвертер: перевод бинарный в hex

Минус:
#define MINUS 0x80000000 // 10000000 00000000 00000000 00000000

Узнать биты:

if(bit[3] & MINUS) - истина, если знак минуса стоит

Установить 1
bits[3] |= MINUS

Установить 0
bits[3] &= ~MINUS

Поменять бит на противоположный. negate
bits[3] ^= MINUS

### Структура decimal