#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// пошук четвертої крапки з кінця файлу
bool FindFourthDot(char* fname, int& i, int& j)
{
    ifstream fin(fname); // відкрили файл для зчитування
    if (!fin)
        return false;

    string s; // прочитаний рядок
    int k = 0; // загальна кількість крапок

    // підраховуємо кількість крапок у файлі
    while (getline(fin, s))
    {
        for (unsigned pos = 0; pos < s.length(); pos++)
            if (s[pos] == '.')
                k++;
    }

    if (k < 4)
        return false;

    int number = k - 3; // номер потрібної крапки від початку файлу
    int count = 0;      // лічильник знайдених крапок
    int line = 0;       // номер поточного рядка

    fin.close();
    fin.open(fname); // знову відкрили файл для читання з початку

    while (getline(fin, s))
    {
        line++;

        for (unsigned pos = 0; pos < s.length(); pos++)
        {
            if (s[pos] == '.')
            {
                count++;

                if (count == number)
                {
                    i = line;
                    j = pos + 1; // позиція символу, нумерація з 1
                    return true;
                }
            }
        }
    }

    return false;
}

int main()
{
    char fname[100]; // ім'я файлу
    int i, j;         // номер рядка та позиція крапки

    cout << "enter file name: ";
    cin >> fname;

    if (FindFourthDot(fname, i, j))
        cout << "i = " << i << ", j = " << j << endl;
    else
        cout << "File could not be opened or contains fewer than four dots."
             << endl;

    return 0;
}