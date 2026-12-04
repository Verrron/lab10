
#define _CRT_SECURE_NO_DEPRECATE
#include <locale.h>
#include <stdio.h>
#include <math.h>

#define PI 3.14159265f

int task_1();
int task_2();
int task_3();

int main()
{
    setlocale(LC_ALL, "Russian");

    //task_1();
    //task_2();
    task_3();
    return 0;
}

double fa(double x) {
    double y;
    if (x <= 3) {
        y = x * x - 3 * x + 9;
    }
    else {
        y = 1 / (x * x * x + 3);
    }
    return y;
}

double fb(double x) {
    return x * exp(sin(x * x));
}

int task_1()
{
    double x;
    int n;

    printf("Введите x: ");
    scanf("%lf", &x);

    printf("Меню для выбора расчета\n");
    printf("1 - fa(x)\n");
    printf("2 - fb(x)\n");
    printf("3 - произведение\n");
    printf("4 - разность квадратов\n");
    printf("5 - удвоенная сумма\n");
    printf("Выбрать 1,2,3,4 или 5: ");
    scanf("%d", &n);

    if (n == 1) {
        printf("fa(x)=%lf\n", fa(x));
    }
    else if (n == 2) {
        printf("fb(x)=%lf\n", fb(x));
    }
    else if (n == 3) {
        printf("Произведение = %lf\n", fa(x) * fb(x));
    }
    else if (n == 4) {
        printf("Разность квадратов = %lf\n", fa(x) * fa(x) - fb(x) * fb(x));
    }
    else if (n == 5) {
        printf("Удвоенная сумма = %lf\n", 2 * (fa(x) + fb(x)));
    }
    return 0;
}

double fact(int n)
{
    double f = 1;
    int i;
    for (i = 1; i <= n; i++) {
        f = f * i;
    }
    return f;
}

// способ 2
double sin_n(double x, int N)
{
    double s = 0;
    int k;
    for (k = 1; k <= N; k++) {
        s = s + pow(-1, k - 1) * pow(x, 2 * k - 1) / fact(2 * k - 1);
    }
    return s;
}

// способ 3
double sin_eps(double x, double eps)
{
    double s = 0, t;
    int k = 1;
    do {
        t = pow(-1, k - 1) * pow(x, 2 * k - 1) / fact(2 * k - 1);
        s = s + t;
        k++;
    } while (fabs(t) > eps);
    return s;
}

int task_2()
{
    double x, eps;
    int N;

    printf("Введите x: ");
    scanf("%lf", &x);
    printf("Введите N: ");
    scanf("%d", &N);
    printf("Введите eps: ");
    scanf("%lf", &eps);

    printf("1 способ, с помощью стандартной библиотеки sin(x) = %lf\n", sin(x));
    printf("2 способ sin_n(x, N) = %lf\n", sin_n(x, N));
    printf("3 способ sin_eps(x, eps) = %lf\n", sin_eps(x, eps));
    return 0;
}

// ДЗ: остроугольный треугольник

// третья сторона по теореме косинусов
float side_o(float a, float s, float t)
{
    float rad = a * PI / 180;
    return sqrt(s * s + t * t - 2 * s * t * cos(rad));
}

// 1) площадь
float area_triangle(float a, float s, float t)
{
    float rad = a * PI / 180;
    return 0.5f * s * t * sin(rad);
}

// проверка: остроугольный ли (1 - да, 0 - нет)
int is_acute(float s, float t, float o)
{
    float s2 = s * s, t2 = t * t, o2 = o * o;
    if (s2 < t2 + o2 && t2 < s2 + o2 && o2 < s2 + t2)
        return 1;
    return 0;
}

// 2) определение и параметры
void print_definition(void)
{
    printf("Остроугольный треугольник - треугольник, "
        "у которого все три угла меньше 90 градусов.\n");
}

void print_params(float a, float s, float t, float o)
{
    printf("Угол alpha = %.1f град\n", a);
    printf("Сторона s = %.2f\n", s);
    printf("Сторона t = %.2f\n", t);
    printf("Сторона o = %.2f\n", o);
}

// 3) рисование треугольника
void draw_triangle(int n, char c)
{
    int i, j;
    for (i = 1; i <= n; i++)
    {
        for (j = 1; j <= n - i; j++)
            printf(" ");
        for (j = 1; j <= 2 * i - 1; j++)
            printf("%c", c);
        printf("\n");
    }
}

int task_3()
{
    float a, s, t, o;
    int choice;

    printf("Введите угол alpha (в градусах): ");
    scanf("%f", &a);
    printf("Введите сторону s: ");
    scanf("%f", &s);
    printf("Введите сторону t: ");
    scanf("%f", &t);

    if (a <= 0 || a >= 90 || s <= 0 || t <= 0)
    {
        printf("Ошибка: угол должен быть от 0 до 90, стороны > 0\n");
        return 0;
    }

    o = side_o(a, s, t);
    if (!is_acute(s, t, o))
    {
        printf("Такой треугольник не остроугольный\n");
        return 0;
    }

    printf("\nМеню:\n");
    printf("1 - рассчитать площадь\n");
    printf("2 - вывести определение фигуры\n");
    printf("3 - нарисовать фигуру\n");
    printf("Выбор: ");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
        printf("Площадь = %.2f\n", area_triangle(a, s, t));
        break;
    case 2:
        print_definition();
        print_params(a, s, t, o);
        break;
    case 3:
        draw_triangle((int)s, '*');
        break;
    default:
        printf("Нет такого пункта меню\n");
    }
    return 0;
}