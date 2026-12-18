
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
 * Розв'язання рівняння методом половинного ділення.
 * Проміжок послідовно звужується до заданої точності.
 */
void bisection(double a, double b, double eps, int max)
{
    double x;
    int i = 0;

    while ((b - a) / 2 > eps && i < max)
    {
        x = a + (b - a) / 2;
        i++;

        /* Перевірка точного кореня та зміни знака. */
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

    /* Виведення отриманого наближення кореня. */
    x = a + (b - a) / 2;

    printf("\nRoot approximation = %.10f\n", x);
    printf("f(x) = %.10e\n", function(x));
    printf("Iterations = %d\n", i);

    if ((b - a) / 2 > eps)
        printf("Iteration limit reached.\n");
}

/**
 * Розв'язання рівняння методом хорд.
 * Нове наближення визначається точкою перетину
 * хорди графіка функції з віссю аргументів.
 */
void chord(double a, double b, double eps, int max)
{
    double x = a, previous;
    double fa, fb, fx;
    int i = 0, success = 0;

    do
    {
        previous = x;
        fa = function(a);
        fb = function(b);

        /* Захист від ділення на нуль. */
        if (fb == fa)
            break;

        /* Обчислення нового наближення методом хорд. */
        x = a - (fa / (fb - fa)) * (b - a);
        fx = function(x);
        i++;

        if (!isfinite(x) || !isfinite(fx))
            break;

        /* Перевірка критерію завершення обчислень. */
        if (fx == 0 || (i > 1 &&
            fabs(x - previous) <= eps && fabs(fx) <= eps))
        {
            success = 1;
            break;
        }

        /* Оновлення меж проміжку ізоляції кореня. */
        if ((fa < 0) != (fx < 0))
            b = x;
        else
            a = x;

    } while (i < max);

    /* Виведення результатів методу хорд. */
    printf("\nRoot approximation = %.10f\n", x);
    printf("f(x) = %.10e\n", function(x));
    printf("Iterations = %d\n", i);

    if (!success)
        printf("Required accuracy not confirmed.\n");
}

int main(void)
{
    double a, b, eps, fa, fb;
    int method, max;

    /* Формування меню вибору чисельного методу. */
    printf("1 - Bisection method\n");
    printf("2 - Chord method\n");
    printf("Select method: ");

    if (scanf("%d", &method) != 1 ||
        (method != 1 && method != 2))
    {
        printf("Invalid method!\n");
        return 1;
    }

    /* Введення та валідація меж проміжку. */
    printf("Enter a and b: ");

    if (scanf("%lf %lf", &a, &b) != 2 ||
        !isfinite(a) || !isfinite(b) ||
        a >= b || !isfinite(b - a))
    {
        printf("Invalid interval!\n");
        return 1;
    }

    /* Перевірка значень функції на межах проміжку. */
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

    /* Введення допустимої похибки. */
    printf("Enter accuracy: ");

    if (scanf("%lf", &eps) != 1 ||
        !isfinite(eps) || eps <= 0)
    {
        printf("Invalid accuracy!\n");
        return 1;
    }

    /* Введення обмеження кількості ітерацій. */
    printf("Enter maximum iterations: ");

    if (scanf("%d", &max) != 1 || max <= 0)
    {
        printf("Invalid iteration limit!\n");
        return 1;
    }

    /* Виконання обраного чисельного методу. */
    if (method == 1)
        bisection(a, b, eps, max);
    else
        chord(a, b, eps, max);

    return 0;
}
