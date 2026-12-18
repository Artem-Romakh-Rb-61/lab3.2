
/*
 * Лабораторна робота № 3.2
 * Тема: Розв'язання нелінійних рівнянь
 * Варіант: 14
 * Автор: Ромах Артем
 */

#include <stdio.h>
#include <math.h>

/* Обчислення математичної функції варіанта 14. */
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

/**
 * Пошук кореня методом половинного ділення.
 * Параметр eps визначає допустиму похибку,
 * max визначає максимальну кількість ітерацій.
 */
void bisection(double a, double b, double eps, int max)
{
    double x = a;
    int i = 0;

    /* Послідовне звуження проміжку ізоляції кореня. */
    while ((b - a) / 2 > eps && i < max)
    {
        x = a + (b - a) / 2;
        i++;

        /* Визначення половини проміжку, що містить корінь. */
        if (function(x) == 0)
        {
            a = b = x;
            break;
        }

        if ((function(a) < 0) != (function(x) < 0))
            b = x;
        else
            a = x;
    }

    /* Обчислення остаточного наближення кореня. */
    x = a + (b - a) / 2;

    /* Виведення результатів чисельного обчислення. */
    printf("\nRoot approximation = %.10f\n", x);
    printf("f(x) = %.10e\n", function(x));
    printf("Iterations = %d\n", i);

    if ((b - a) / 2 > eps)
        printf("Iteration limit reached.\n");
    else
        printf("Required accuracy achieved.\n");
}

int main(void)
{
    double a, b, eps, fa, fb;
    int method, max;

    /* Вибір чисельного методу розв'язання рівняння. */
    printf("1 - Bisection method\n");
    printf("2 - Chord method\n");
    printf("Select method: ");

    if (scanf("%d", &method) != 1 ||
        (method != 1 && method != 2))
    {
        printf("Invalid method!\n");
        return 1;
    }

    /* Введення та перевірка меж проміжку. */
    printf("Enter a and b: ");

    if (scanf("%lf %lf", &a, &b) != 2 ||
        !isfinite(a) || !isfinite(b) ||
        a >= b || !isfinite(b - a))
    {
        printf("Invalid interval!\n");
        return 1;
    }

    /* Перевірка знаків функції на межах проміжку. */
    fa = function(a);
    fb = function(b);

    if (!isfinite(fa) || !isfinite(fb))
    {
        printf("Invalid function values!\n");
        return 1;
    }

    if (fa == 0 || fb == 0)
    {
        printf("Root = %.10f\n", fa == 0 ? a : b);
        printf("Iterations = 0\n");
        return 0;
    }

    if ((fa < 0) == (fb < 0))
    {
        printf("No sign change!\n");
        return 1;
    }

    /* Введення допустимої похибки обчислення. */
    printf("Enter accuracy: ");

    if (scanf("%lf", &eps) != 1 ||
        !isfinite(eps) || eps <= 0)
    {
        printf("Invalid accuracy!\n");
        return 1;
    }

    /* Введення максимальної кількості ітерацій. */
    printf("Enter maximum iterations: ");

    if (scanf("%d", &max) != 1 || max <= 0)
    {
        printf("Invalid iteration limit!\n");
        return 1;
    }

    /* Виклик обраного методу розв'язання рівняння. */
    if (method == 1)
        bisection(a, b, eps, max);
    else
        printf("Chord method is not implemented yet.\n");

    return 0;
}
