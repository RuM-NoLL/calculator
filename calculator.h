// calculator.h
#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <vector>

// Объявления функций (без реализации)
double determinant(std::vector<std::vector<double>> matrix, int n);
std::vector<std::vector<double>> replaceColumn(std::vector<std::vector<double>> matrix,
    std::vector<double> constants,
    int col, int n);
bool solveCramer(const std::vector<std::vector<double>>& matrix,
    const std::vector<double>& constants,
    std::vector<double>& solutions);
bool verifySolution(const std::vector<std::vector<double>>& matrix,
    const std::vector<double>& constants,
    const std::vector<double>& solutions);

#endif // CALCULATOR_H