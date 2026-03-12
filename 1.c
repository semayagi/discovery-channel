// gcc 1.c -o 1; ./1.exe
// gcc 1.c -o 1; ./1
#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 0
#define MEMORY_ERROR 1
#define INCORRECT_INPUT 2
#define NULL_REFERENCE_INPUT 3

#define SIGN_MASK (1u << (sizeof(int) * 8 - 1)) // we live in (2^8)^sizeof(int) number system => digit is 8 * sizeof(int) bits long => need mask 8 * sizeof(int) bits long with 1 at the beginning to check the sign.
#define ABS_MASK (~SIGN_MASK)

// Welcome to my билингвальный код

// the structure of the polynomial
typedef struct BigInt
{
    int high_digit; // the high bit of the high digit stores the info about SIGN
    unsigned int *coefs;
    // coefs[0] = n = power-1
    // coefs[1:n] are digits in LE format
    // base: (2^8)^sizeof(int)
    /* как в unsigned int влезает 8*sizeof(int)-битная цифра?
       Ответ: unsigned int - 32 бита, sizeof(int) обычно 4
       А если больше?...
    */
} BigInt;

int GetSign(BigInt *big_int)
{
    /*
        Знак длинного целого числа - проверяется по старшему разряду применением к нему маски
        Вход: длинное целое число
        Выход: 0 - "+", 1 - "-"
    */

    if (big_int == NULL)
    {
        return NULL_REFERENCE_INPUT;
    }

    return (big_int->high_digit & SIGN_MASK) != 0;
}

int Init(BigInt **big_int, int power, unsigned int *coefs)
{
    /*
        Инициализация длинного целого числа.
        Вход: двойной указатель на длинное целое число, количество цифр, массив коэффициентов (функция не отвечает за то, как он был получен)
        Выход: статус выполнения типа int (описаны в начале файла)
    */

    if (big_int == NULL)
        return NULL_REFERENCE_INPUT;

    *big_int = (BigInt *)malloc(sizeof(BigInt));
    if (*big_int == NULL)
        return MEMORY_ERROR;

    (*big_int)->high_digit = coefs[0];
    // Allocate memory for polynomial coefficients array
    (*big_int)->coefs = (unsigned int *)calloc((power + 1), sizeof(unsigned int));
    if ((*big_int)->coefs == NULL)
        return MEMORY_ERROR;

    (*big_int)->coefs[0] = power - 1;
    for (int i = 1; i < power; i++)
        (*big_int)->coefs[i] = coefs[power - i];

    return SUCCESS;
}

void DeInit(BigInt **big_int)
{
    if (big_int && *big_int)
    {
        free((*big_int)->coefs);
        free(*big_int);
        *big_int = NULL;
    }
}

int SumMagnitude(BigInt *a, const BigInt *b)
{
    /*
        Сложение МОДУЛЕЙ чисел с сохранением в первое число
        Вход: указатель на первое число, неизменяемый указатель на второе
        Выход: статус-код
    */

    if (!a || !b)
        return NULL_REFERENCE_INPUT;

    unsigned int carry = 0; // перенос
    unsigned int lenA = a->coefs[0];
    unsigned int lenB = b->coefs[0];
    unsigned int maxLen = lenA > lenB ? lenA : lenB;

    // Realloc a->coefs if needed to make it able to store sum
    if (maxLen > lenA)
    {
        // Realloc to (maxLen + 1) because summing can add new bit to our number
        unsigned int *new_coefs = realloc(a->coefs, (maxLen + 1) * sizeof(unsigned int));
        if (!new_coefs)
            return MEMORY_ERROR;
        a->coefs = new_coefs;

        // Обнуляем новые цифры
        for (unsigned int i = lenA; i <= maxLen; i++)
            a->coefs[i] = 0;
        a->coefs[0] = maxLen;
        lenA = maxLen;
    }
    // Otherwise don't realloc a->coefs because if you sum n-bit number with (n-1)-bit you'll never get (n+2)-bit number

    // Сложение цифр
    for (unsigned int i = 1; i <= lenB; i++)
    {
        unsigned long long sum = (unsigned long long)a->coefs[i] + b->coefs[i] + carry;

        a->coefs[i] = (unsigned int)sum; //
        carry = (unsigned int)(sum >> (sizeof(unsigned int) >> 3));
    }

    // If carry remains - add new digit
    if (carry)
    {
        unsigned int *new_coefs = realloc(a->coefs, (lenA + 2) * sizeof(unsigned int));
        if (!new_coefs)
            return MEMORY_ERROR;
        a->coefs = new_coefs;
        a->coefs[lenA] = carry;
        a->coefs[0] = lenA + 1;
    }
}
int SumInternal(BigInt *a, const BigInt *b)
{
    /*
        Сложение чисел с сохранением в первое число
        Вход: указатель на первое число, неизменяемый указатель на второе
        Выход: статус-код
    */
    /*
    Логика сложения со знаком
     Если знаки одинаковые => складываем модули, знак результата = знак слагаемых.
     Если знаки разные => вычитаем из большего модуля меньший, знак результата = знак большего по модулю.
    */
}

BigInt *SumExternal(const BigInt *a, const BigInt *b)
{
}

int Loword(int value)
{
    unsigned int mask = (1 << (sizeof(value) << 2)) - 1;
    return value & mask;
}

int Hiword(int value)
{
    unsigned int mask = (1 << (sizeof(value) << 2)) - 1;
    return (value >> (sizeof(value << 2))) & mask;
}

int main()
{
    BigInt *big_int1, *big_int2;
    int coefs1[5] = {1, 2, 3, 4, 5};
    int coefs2[4] = {3, 2, 3, 4};
    int result1 = Init(&big_int1, 5, coefs1);
    int result2 = Init(&big_int2, 4, coefs2);
    printf("%d ", big_int1->high_digit);
    for (int i = 0; i < 5; i++)
    {
        printf("%d", (big_int1->coefs)[i]);
    }
    printf("\n%d ", big_int1->high_digit);
    for (int i = 0; i < 4; i++)
    {
        printf("%d", (big_int2->coefs)[i]);
    }

    // SumMagnitude(big_int1, big_int2);
    // printf("\n%d ", big_int1->high_digit);
    // for (int i = 0; i < 5; i++)
    // {
    //     printf("%d", (big_int1->coefs)[i]);
    // }
}
