
/*
 * Лабораторна робота № 3.2
 * Тема: Розв'язання нелінійних рівнянь
 * Варіант: 14
 * Автор: Ромах Артем
 */

#include <stdio.h>
#include <math.h>
#include <time.h>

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
 * Чисельна перевірка монотонності функції.
 * Аналізується знак похідної у 1001 точці.
 */
int checkInterval(double a, double b)
{
    double d = derivative(a);

    if (!isfinite(d) || d == 0)
        return 0;

    for (int i = 1; i <= 1000; i++)
    {
        double x = a + (b - a) * (i / 1000.0);
        double dx = derivative(x);

        if (!isfinite(dx) || dx == 0 ||
            (dx < 0) != (d < 0))
            return 0;
    }

    return 1;
}

/* Керування обчисленнями після досягнення ліміту. */
int continueCalculation(int *unlimited)
{
    int choice;

    printf("\nIteration limit reached.\n");
    printf("1 - Continue with the same limit\n");
    printf("2 - Continue without limit\n");
    printf("3 - Stop calculation\n");
    printf("Select option: ");

    if (scanf("%d", &choice) != 1)
        return 0;

    if (choice == 2)
        *unlimited = 1;

    return choice == 1 || choice == 2;
}

/**
 * Чисельне розв'язання нелінійного рівняння
 * методом хорд або половинного ділення.
 */
void solve(double a, double b, double eps,
           int max, int method, int debug)
{
    double x = a, previous, fx;
    double fa = function(a), fb = function(b);
    int i = 0, unlimited = 0, success = 0;

    /* Початок вимірювання процесорного часу. */
    clock_t start = clock();

    while (1)
    {
        /* Контроль максимальної кількості ітерацій. */
        if (!unlimited && i > 0 && i % max == 0)
        {
            if (!continueCalculation(&unlimited))
                break;
        }

        previous = x;

        /* Обчислення нового наближення кореня. */
        if (method == 1)
            x = a + (b - a) / 2;
        else
        {
            if (fb == fa)
                break;

            x = a - fa / (fb - fa) * (b - a);
        }

        fx = function(x);
        i++;

        /* Перевірка коректності обчислень. */
        if (!isfinite(x) || !isfinite(fx))
            break;

        /* Виведення результатів кожної ітерації. */
        if (debug)
            printf("%4d | %.12f | %.6e\n", i, x, fx);

        /* Перевірка досягнення заданої точності. */
        if (fx == 0 ||
            (method == 1 && (b - a) / 2 <= eps) ||
            (method == 2 && i > 1 &&
             fabs(x - previous) <= eps && fabs(fx) <= eps))
        {
            success = 1;
            break;
        }

        /* Захист від втрати чисельної точності. */
        if (x <= a || x >= b)
        {
            printf("Numerical precision limit reached.\n");
            break;
        }

        /* Оновлення меж проміжку ізоляції кореня. */
        if ((fa < 0) != (fx < 0))
        {
            b = x;
            fb = fx;
        }
        else
        {
            a = x;
            fa = fx;
        }
    }

    /* Завершення вимірювання процесорного часу. */
    clock_t finish = clock();
    double seconds = (double)(finish - start) / CLOCKS_PER_SEC;

    /* Формування підсумкових результатів обчислення. */
    printf("\n========== RESULTS ==========\n");
    printf("Root approximation = %.12f\n", x);
    printf("f(x) = %.10e\n", function(x));
    printf("Iterations = %d\n", i);
    printf("CPU time = %.6f s\n", seconds);

    if (success)
        printf("Required accuracy achieved.\n");
    else
        printf("Calculation stopped without confirmed accuracy.\n");
}

int main(void)
{
    double a, b, eps, fa, fb;
    int method, max, debug;

    /* Формування текстового меню користувача. */
    printf("1 - Bisection method\n");
    printf("2 - Chord method\n");
    printf("Select method: ");

    if (scanf("%d", &method) != 1 ||
        (method != 1 && method != 2))
        return 1;

    /* Введення та валідація меж проміжку. */
    printf("Enter a and b: ");

    if (scanf("%lf %lf", &a, &b) != 2 ||
        !isfinite(a) || !isfinite(b) ||
        a >= b || !isfinite(b - a))
        return 1;

    /* Перевірка значень функції на межах. */
    fa = function(a);
    fb = function(b);

    if (!isfinite(fa) || !isfinite(fb))
        return 1;

    if (fa == 0 || fb == 0)
    {
        printf("Root = %.12f\n", fa == 0 ? a : b);
        printf("f(x) = 0\n");
        printf("Iterations = 0\n");
        return 0;
    }

    if ((fa < 0) == (fb < 0))
    {
        printf("No sign change!\n");
        return 1;
    }

    /* Чисельна перевірка проміжку ізоляції кореня. */
    printf("f(a) = %.6e\n", fa);
    printf("f(b) = %.6e\n", fb);
    printf("f'(a) = %.6e\n", derivative(a));
    printf("f'(b) = %.6e\n", derivative(b));

    if (!checkInterval(a, b))
    {
        printf("Monotonicity check failed. Try a smaller interval.\n");
        return 1;
    }

    printf("Numerical monotonicity check passed.\n");

    /* Введення допустимої похибки. */
    printf("Enter accuracy: ");

    if (scanf("%lf", &eps) != 1 ||
        !isfinite(eps) || eps <= 0)
        return 1;

    /* Встановлення максимальної кількості ітерацій. */
    printf("Enter maximum iterations: ");

    if (scanf("%d", &max) != 1 || max <= 0)
        return 1;

    /* Налаштування режиму покрокового виведення. */
    printf("Debug mode (0 - No, 1 - Yes): ");

    if (scanf("%d", &debug) != 1 ||
        (debug != 0 && debug != 1))
        return 1;

    /* Запуск чисельного розв'язання рівняння. */
    solve(a, b, eps, max, method, debug);

    return 0;
}
