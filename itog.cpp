#include <iostream>
#include <Windows.h>
#include <iomanip>
#include <cmath>

const int N = 4;

double t[N] = { 0, 1, 2, 3 };
double v[N] = { 10, 25, 22, -5 };

double coef[N];

// Построение таблицы разделённых разностей
void raznosti()
{
    for (int i = 0; i < N; i++)
    {
        coef[i] = v[i];
    }

    for (int j = 1; j < N; j++)
    {
        for (int i = N - 1; i >= j; i--)
        {
            coef[i] = (coef[i] - coef[i - 1]) / (t[i] - t[i - j]);
        }
    }
}

// Вычисление многочлена Ньютона
double nyuton(double x)
{
    double result = coef[N - 1];
    for (int i = N - 2; i >= 0; i--)
    {
        result = result * (x - t[i]) + coef[i];
    }
    return result;
}

// Метод бисекции
double bisekciya(double a, double b, double eps)
{
    while ((b - a) / 2 > eps)
    {
        double c = (a + b) / 2;
        if (nyuton(a) * nyuton(c) <= 0)
        {
            b = c;
        }
        else
        {
            a = c;
        }
    }
    return (a + b) / 2;
}

// Метод Симпсона
double simpson(double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = nyuton(a) + nyuton(b);

    for (int i = 1; i < n; i++)
    {
        double x = a + i * h;

        if (i % 2 == 0)
        {
            sum += 2 * nyuton(x);
        }
        else
        {
            sum += 4 * nyuton(x);
        }
    }
    return sum * h / 3;
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    std::cout << std::fixed << std::setprecision(8);

    // Задание 1
    raznosti();

    std::cout << "Задание №1\n";
    std::cout << "Коэффициенты Ньютона: ";

    for (int i = 0; i < N; i++)
    {
        std::cout << coef[i] << " ";
    }

    std::cout << "\n";

    std::cout << "Скорость при t = 1.5: " << nyuton(1.5) << " м/с\n";


    // Задание 2
    std::cout << "\nЗадание №2\n";

    double root = bisekciya(2, 3, 0.000001);

    std::cout << "Время достижения апекса: " << root << " с\n";
    std::cout << "Точность вычисления: 0.000001 с\n";


    // Задание 3
    std::cout << "\nЗдание №3\n";

    double S2 = simpson(0, 2, 2);
    double S4 = simpson(0, 2, 4);

    double R = std::abs(S4 - S2) / 15.0;
    double S = S4 + (S4 - S2) / 15.0;

    std::cout << "Путь при n = 2: " << S2 << " м\n";
    std::cout << "Путь при n = 4: " << S4 << " м\n";
    std::cout << "Погрешность по правилу Рунге: " << R << " м\n";
    std::cout << "Уточненное значение пути: " << S << " м\n";


    return 0;
}