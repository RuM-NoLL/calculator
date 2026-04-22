// qa_tests.cpp
#include "calculator.h"
#include <iostream>
#include <vector>
#include <cmath>
#include <chrono>
#include <cstdlib>

using namespace std;

class QATester {
private:
    int testsPassed = 0;
    int testsFailed = 0;
    vector<string> failedTestsNames;

    void logResult(const string& testName, bool passed, const string& message = "") {
        if (passed) {
            cout << "  OK " << testName << " - ПРОЙДЕН";
            testsPassed++;
        }
        else {
            cout << "  X " << testName << " - ПРОВАЛЕН";
            testsFailed++;
            failedTestsNames.push_back(testName);
            if (!message.empty()) {
                cout << " (" << message << ")";
            }
        }
        cout << endl;
    }

    bool compareDouble(double a, double b, double epsilon = 1e-9) {
        return fabs(a - b) < epsilon;
    }

public:
    void test_Determinant_2x2() {
        vector<vector<double>> matrix = { {2, 3}, {4, 5} };
        double expected = 2 * 5 - 3 * 4;
        double result = determinant(matrix, 2);
        logResult("Определитель 2x2", compareDouble(result, expected));
    }

    void test_Determinant_3x3() {
        vector<vector<double>> matrix = { {1, 2, 3}, {4, 5, 6}, {7, 8, 10} };
        double expected = 1 * (5 * 10 - 6 * 8) - 2 * (4 * 10 - 6 * 7) + 3 * (4 * 8 - 5 * 7);
        double result = determinant(matrix, 3);
        logResult("Определитель 3x3", compareDouble(result, expected));
    }

    void test_Determinant_Identity() {
        vector<vector<double>> matrix = { {1, 0, 0}, {0, 1, 0}, {0, 0, 1} };
        double result = determinant(matrix, 3);
        logResult("Определитель единичной матрицы", compareDouble(result, 1.0));
    }

    void test_Solve_Simple2x2() {
        vector<vector<double>> matrix = { {1, 2}, {3, 4} };
        vector<double> constants = { 5, 11 };
        vector<double> solutions;

        bool solved = solveCramer(matrix, constants, solutions);

        logResult("Решение найдено для 2x2", solved);
        if (solved) {
            logResult("  x1 = 1", compareDouble(solutions[0], 1.0));
            logResult("  x2 = 2", compareDouble(solutions[1], 2.0));
        }
    }

    void test_Solve_WithFractions() {
        vector<vector<double>> matrix = { {2, 4}, {3, 2} };
        vector<double> constants = { 7, 6 };
        vector<double> solutions;

        solveCramer(matrix, constants, solutions);

        logResult("Дробные корни x1=0.5", compareDouble(solutions[0], 0.5));
        logResult("Дробные корни x2=1.5", compareDouble(solutions[1], 1.5));
    }

    void test_Solve_3x3() {
        vector<vector<double>> matrix = { {1, 1, 1}, {1, 2, 3}, {1, 3, 6} };
        vector<double> constants = { 6, 14, 25 };
        vector<double> solutions;

        solveCramer(matrix, constants, solutions);

        logResult("3x3 x1=1", compareDouble(solutions[0], 1.0));
        logResult("3x3 x2=2", compareDouble(solutions[1], 2.0));
        logResult("3x3 x3=3", compareDouble(solutions[2], 3.0));
    }

    void test_Solve_Negative() {
        vector<vector<double>> matrix = { {2, -1}, {-3, 4} };
        vector<double> constants = { 0, -5 };
        vector<double> solutions;

        solveCramer(matrix, constants, solutions);

        logResult("Отрицательные x1=-1", compareDouble(solutions[0], -1.0));
        logResult("Отрицательные x2=-2", compareDouble(solutions[1], -2.0));
    }

    void test_Solve_ZeroDeterminant() {
        vector<vector<double>> matrix = { {1, 2}, {2, 4} };
        vector<double> constants = { 3, 6 };
        vector<double> solutions;

        bool solved = solveCramer(matrix, constants, solutions);

        logResult("Вырожденная система (нет решения)", !solved);
    }

    void test_Solve_1x1() {
        vector<vector<double>> matrix = { {5} };
        vector<double> constants = { 15 };
        vector<double> solutions;

        solveCramer(matrix, constants, solutions);

        logResult("1x1 система x=3", compareDouble(solutions[0], 3.0));
    }

    void test_Edge_LargeNumbers() {
        vector<vector<double>> matrix = { {1000000, 2000000}, {3000000, 4000000} };
        vector<double> constants = { 3000000, 7000000 };
        vector<double> solutions;

        bool solved = solveCramer(matrix, constants, solutions);

        logResult("Большие числа - решение найдено", solved);
        if (solved) {
            logResult("  x1=1", compareDouble(solutions[0], 1.0, 1e-6));
            logResult("  x2=1", compareDouble(solutions[1], 1.0, 1e-6));
        }
    }

    void runAllTests() {
        cout << "\n╔══════════════════════════════════════════════════╗\n";
        cout << "║         ЗАПУСК QA ТЕСТИРОВАНИЯ                  ║\n";
        cout << "╚══════════════════════════════════════════════════╝\n";

        cout << "\n📋 ФУНКЦИОНАЛЬНЫЕ ТЕСТЫ:\n";
        cout << "─────────────────────────────────────────────────\n";
        test_Determinant_2x2();
        test_Determinant_3x3();
        test_Determinant_Identity();
        test_Solve_Simple2x2();
        test_Solve_WithFractions();
        test_Solve_3x3();
        test_Solve_Negative();
        test_Solve_ZeroDeterminant();
        test_Solve_1x1();

        cout << "\n📊 ТЕСТЫ ГРАНИЧНЫХ ЗНАЧЕНИЙ:\n";
        cout << "─────────────────────────────────────────────────\n";
        test_Edge_LargeNumbers();

        cout << "\n╔══════════════════════════════════════════════════╗\n";
        cout << "║                   РЕЗУЛЬТАТЫ                    ║\n";
        cout << "╚══════════════════════════════════════════════════╝\n";
        cout << "✅ Пройдено тестов: " << testsPassed << endl;
        cout << "❌ Провалено тестов: " << testsFailed << endl;

        if (testsFailed > 0) {
            cout << "\n📋 ПРОВАЛЕННЫЕ ТЕСТЫ:\n";
            for (const auto& name : failedTestsNames) {
                cout << "  - " << name << endl;
            }
        }

        double successRate = (double)testsPassed / (testsPassed + testsFailed) * 100;
        cout << "\n📈 Успешность: " << fixed << successRate << "%" << endl;
    }
};

// Функция для запуска тестов из main
void runQATests() {
    QATester tester;
    tester.runAllTests();
}