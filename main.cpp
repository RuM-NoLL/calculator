// main.cpp
#include "calculator.h"
#include <iostream>
#include <iomanip>
#include <clocale>
#include <windows.h>

using namespace std;

// Объявление функции из qa_tests.cpp
void runQATests();

// Интерактивный режим
void interactiveMode() {
    int n;
    cout << "\n=== ИНТЕРАКТИВНЫЙ РЕЖИМ ===\n";
    cout << "Введите количество неизвестных: ";
    cin >> n;

    if (n <= 0 || n > 10) {
        cout << "Ошибка: количество неизвестных должно быть от 1 до 10\n";
        return;
    }

    vector<vector<double>> matrix(n, vector<double>(n));
    vector<double> constants(n);

    cout << "\nВведите коэффициенты матрицы:\n";
    for (int i = 0; i < n; i++) {
        cout << "Уравнение " << i + 1 << ":\n";
        for (int j = 0; j < n; j++) {
            cout << "  a[" << i + 1 << "][" << j + 1 << "] = ";
            cin >> matrix[i][j];
        }
    }

    cout << "\nВведите свободные члены:\n";
    for (int i = 0; i < n; i++) {
        cout << "  b[" << i + 1 << "] = ";
        cin >> constants[i];
    }

    cout << "\n=== ВВЕДЕННАЯ СИСТЕМА ===\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << setw(8) << matrix[i][j] << " * x" << j + 1;
            if (j < n - 1) cout << " + ";
        }
        cout << " = " << setw(8) << constants[i] << endl;
    }

    vector<double> solutions;
    if (solveCramer(matrix, constants, solutions)) {
        cout << "\n=== РЕШЕНИЕ ===\n";
        for (int i = 0; i < n; i++) {
            cout << "x" << i + 1 << " = " << fixed << setprecision(6) << solutions[i] << endl;
        }

        if (verifySolution(matrix, constants, solutions)) {
            cout << "\n✓ Решение проверено и верно!\n";
        }
        else {
            cout << "\n✗ Ошибка: решение не удовлетворяет системе!\n";
        }
    }
    else {
        cout << "\nСистема не имеет единственного решения (определитель = 0)\n";
    }
}

int main() {

    setlocale(LC_ALL, "ru_RU.UTF-8");

    cout << "╔════════════════════════════════════════╗\n";
    cout << "║   КАЛЬКУЛЯТОР СИСТЕМ УРАВНЕНИЙ         ║\n";
    cout << "╚════════════════════════════════════════╝\n";

    int choice;
    cout << "\nВыберите режим работы:\n";
    cout << "1 - Интерактивный режим (решение своей системы)\n";
    cout << "2 - Запустить QA тесты\n";
    cout << "3 - Запустить тесты и перейти в интерактивный режим\n";
    cout << "Ваш выбор: ";
    cin >> choice;

    switch (choice) {
    case 1:
        interactiveMode();
        break;
    case 2:
        runQATests();
        break;
    case 3:
        runQATests();
        interactiveMode();
        break;
    default:
        cout << "Неверный выбор. Запускаю интерактивный режим...\n";
        interactiveMode();
        break;
    }

    cout << "\nНажмите Enter для выхода...";
    cin.ignore();
    cin.get();

    return 0;
}