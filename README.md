# Домашнее задание к lab10
### вариант 8

### Задача
Составьте программу, которая для заданной пользователем фигуры:
![Блок-схема алгоритма](lab9_dz2.png)
предлагает меню выбора одной из операций:
1) рассчитать площадь;
2) вывести определение фигуры;
3) нарисовать фигуру.

### Алгоритм
Ввести угол α (в градусах), сторону s и сторону t.
Найти третью сторону по теореме косинусов: o = sqrt(s² + t² − 2·s·t·cos α).
Проверить, что треугольник остроугольный: квадрат наибольшей стороны должен быть меньше суммы квадратов двух других.
Показать меню и выполнить выбранное действие:
1: площадь S = ½·s·t·sin α (функция area_triangle);
2: вывод определения и параметров (функции print_definition, print_params);
3: рисование символом '*' (функция draw_triangle).

### Решение

```
#define _CRT_SECURE_NO_DEPRECATE
#include <locale.h>
#include <stdio.h>
#include <math.h>
#define PI 3.14159265f
float side_o(float a, float s, float t)
{
    float rad = a * PI / 180;
    return sqrt(s * s + t * t - 2 * s * t * cos(rad));
}
float area_triangle(float a, float s, float t)
{
    float rad = a * PI / 180;
    return 0.5f * s * t * sin(rad);
}
int is_acute(float s, float t, float o)
{
    float s2 = s * s, t2 = t * t, o2 = o * o;
    if (s2 < t2 + o2 && t2 < s2 + o2 && o2 < s2 + t2)
        return 1;
    return 0;
}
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
int main() 
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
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
```
### Результат работы программы
Например,
1) ![Блок-схема алгоритма](1_10.png)
2) ![Блок-схема алгоритма](3_10.png)
3) ![Блок-схема алгоритма](3_10.png)

### Блок-схема 
![Блок-схема алгоритма](lab10_shema.png)

### Информация о разработчике
Толстоброва Вероника Олеговна бТИИ-262
