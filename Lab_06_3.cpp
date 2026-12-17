// Lab_06_3.cpp
// Лабораторна робота № 6.3. Опрацювання одновимірних масивів
// за допомогою звичайних функцій та шаблонів.
// Рекурсивний спосіб. Варіант 8.
// Кучер Софія
//
// Написати функцію, яка обчислює суму додатних елементів масиву чисел.

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

// формування масиву цілих чисел випадковими значеннями з діапазону [Low, High]
void Create(int* a, const int size, const int Low, const int High, int i)
{
    a[i] = Low + rand() % (High - Low + 1);
    if (i < size - 1)
        Create(a, size, Low, High, i + 1);
}

// виведення масиву в рядок (шаблон – для масивів будь-якого типу)
template <typename T>
void Print(T* a, const int size, int i)
{
    cout << setw(7) << a[i];
    if (i < size - 1)
        Print<T>(a, size, i + 1);
    else
        cout << endl;
}

// сума додатних елементів масиву цілих чисел – звичайна функція
int SumPositive(int* a, const int size, int i)
{
    if (i < size)
        return (a[i] > 0 ? a[i] : 0) + SumPositive(a, size, i + 1);
    else
        return 0;
}

// сума додатних елементів масиву – шаблон функції (універсальний алгоритм)
template <typename T>
T SumPositive(T* a, const int size, int i)
{
    if (i < size)
        return (a[i] > T() ? a[i] : T()) + SumPositive<T>(a, size, i + 1);
    else
        return T();     // нульове значення типу T
}

int main()
{
    srand((unsigned)time(NULL));    // ініціалізація генератора випадкових чисел

    const int n = 10;
    int a[n];
    Create(a, n, -20, 20, 0);

    cout << "a[] = ";
    Print<int>(a, n, 0);

    int s1 = SumPositive(a, n, 0);
    cout << "SumPositive(a, n)       = " << s1 << endl;

    int s2 = SumPositive<int>(a, n, 0);
    cout << "SumPositive<int>(a, n)  = " << s2 << endl << endl;

    double b[n] = { 1.5, -2.25, 3.0, -4.5, 5.75, 0.0, -7.1, 8.4, -9.9, 10.2 };
    cout << fixed << setprecision(2);
    cout << "b[] = ";
    Print<double>(b, n, 0);

    double s3 = SumPositive<double>(b, n, 0);
    cout << "SumPositive<double>(b, n) = " << s3 << endl;

    system("pause");    // щоб вікно не закривалося одразу
    return 0;
}
