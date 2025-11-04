#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

// Прототипи функцій
void Create(int** a, const int n, const int Low, const int High);
void Print(int** a, const int n);
bool ProcessMatrix(int** a, const int n, int& sum);


//
// "Ховаємо" main() від юніт-тесту
//
#ifndef _UNIT_TEST_
int main()
{
    srand((unsigned)time(NULL));

    int Low = -20;
    int High = 20;
    int n;

    cout << "Enter matrix size n (for n*n): ";
    cin >> n;

    if (n < 2)
    {
        cout << "Matrix size must be at least 2x2." << endl;
        return 1;
    }

    // Виділення пам'яті
    int** a = new int* [n];
    for (int i = 0; i < n; i++)
        a[i] = new int[n];

    Create(a, n, Low, High);
    cout << "Original matrix:" << endl;
    Print(a, n);

    int sum = 0;

    // Виклик функції (Варіант 22)
    if (ProcessMatrix(a, n, sum))
    {
        cout << "Sum of swapped elements (max above + min below) = " << sum << endl;
        cout << "Matrix after swap:" << endl;
        Print(a, n);
    }
    else
    {
        cout << "Could not perform swap." << endl;
    }

    // Звільнення пам'яті
    for (int i = 0; i < n; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}
#endif // Кінець блоку #ifndef


// --- РЕАЛІЗАЦІЯ ФУНКЦІЙ ---

// Функція створення матриці
void Create(int** a, const int n, const int Low, const int High)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            a[i][j] = Low + rand() % (High - Low + 1);
}

// Функція виведення матриці
void Print(int** a, const int n)
{
    cout << endl;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cout << setw(5) << a[i][j];
        cout << endl;
    }
    cout << endl;
}

// Функція (Варіант 22)
bool ProcessMatrix(int** a, const int n, int& sum)
{
    if (n < 2) return false;

    // 1. Пошук Max над головною діагоналлю (i < j)
    int maxVal = a[0][1];
    int max_i = 0;
    int max_j = 1;

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++) // i < j
        {
            if (a[i][j] > maxVal)
            {
                maxVal = a[i][j];
                max_i = i;
                max_j = j;
            }
        }
    }

    // 2. Пошук Min під головною діагоналлю (i > j)
    int minVal = a[1][0];
    int min_i = 1;
    int min_j = 0;

    for (int i = 1; i < n; i++)
    {
        for (int j = 0; j < i; j++) // i > j
        {
            if (a[i][j] < minVal)
            {
                minVal = a[i][j];
                min_i = i;
                min_j = j;
            }
        }
    }

    // 3. Обчислення суми
    sum = maxVal + minVal;

    // 4. Обмін місцями
    int temp = a[max_i][max_j];
    a[max_i][max_j] = a[min_i][min_j];
    a[min_i][min_j] = temp;

    return true;
}