#include <iostream>
#include <Windows.h>
#include <fstream>

using namespace std;

void validateInput() {
    if (cin.fail()) {
        throw "Помилка: некоректне введення даних!";
    }
}

void validateParams(int n) {
    if (n <= 0) {
        throw "Помилка: n повинно бути більше 0!";
    }
}

double calculate(double x, int n) {
    double y = 0;

    if (x < 0) {
        for (int i = 1; i <= n; ++i) {
            y += (i + x) * (i + x);
        }
    }
    else {
        for (int i = 0; i <= n - 1; ++i) {
            double product = 1;

            for (int j = 1; j <= n; ++j) {
                if (i == j) continue; 
                product *= (x + i) / (i - j);
            }

            y += product;
        }
    }

    return y;
}

void main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    double x;
    int n;
    double y = 0;

    bool shouldSaveToFile = false;
    char answer;

    try {
        cout << "Введіть значення n: ";
        cin >> n;
        validateParams(n);
        validateInput();

        cout << "Введіть значення x: ";
        cin >> x;
        validateInput();

        cout << "Бажаєте зберегти результат у файл? (y/n): ";
        cin >> answer;
        validateInput();

        if (answer == 'y' || answer == 'Y') {
            shouldSaveToFile = true;
        }

        y = calculate(x, n);

        cout << "y: " << y << endl;

    }
    catch (const char* error) {
        cerr << error << endl;
    }

    if (shouldSaveToFile) {
            ofstream fout("result.txt");

            if (!fout.is_open()) {
                throw "Помилка: не вдалося відкрити файл для запису!";
            }

            fout << "y: " << y << endl;
            fout.close();

            cout << "Результат збережено у файл 'result.txt'" << endl;
    }
}

