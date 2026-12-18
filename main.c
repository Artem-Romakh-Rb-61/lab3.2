
/*
 * Лабораторна робота № 3.2
 * Тема: Розв'язання нелінійних рівнянь
 * Варіант: 14
 * Автор: Ромах Артем
 */

#include <stdio.h>
#include <math.h>

/**
 * Обчислення значення функції варіанта 14.
 * Параметр x визначає аргумент функції.
 * Повертає обчислене значення f(x).
 */
double function(double x)
{
    return pow(x + 50, 5) * sin((x - 5) / 60.0)
           - pow(x - 15, 3) - 3 * x * x - 20;
}

/* Аналітичне обчислення першої похідної. */
double derivative(double x)
{
    return 5 * pow(x + 50, 4) * sin((x - 5) / 60.0)
           + pow(x + 50, 5) * cos((x - 5) / 60.0) / 60.0
           - 3 * pow(x - 15, 2) - 6 * x;
}

int main(void)
{
    int method;

    /* Формування текстового меню користувача. */
    printf("1 - Bisection method\n");
    printf("2 - Chord method\n");
    printf("Select method: ");

    /* Перевірка коректності вибору методу. */
    if (scanf("%d", &method) != 1 ||
        (method != 1 && method != 2))
    {
        printf("Invalid method!\n");
        return 1;
    }

    /* Виведення назви обраного методу. */
    if (method == 1)
        printf("Bisection method selected.\n");
    else
        printf("Chord method selected.\n");

    return 0;
}
