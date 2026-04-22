// calculator.cpp
#include "calculator.h"
#include <cmath>
#include <vector>

using namespace std;

double determinant(vector<vector<double>> matrix, int n) {
    double det = 0;

    if (n == 1) {
        return matrix[0][0];
    }

    if (n == 2) {
        return matrix[0][0] * matrix[1][1] - matrix[0][1] * matrix[1][0];
    }

    vector<vector<double>> submatrix(n - 1, vector<double>(n - 1));

    for (int x = 0; x < n; x++) {
        int subi = 0;
        for (int i = 1; i < n; i++) {
            int subj = 0;
            for (int j = 0; j < n; j++) {
                if (j == x) continue;
                submatrix[subi][subj] = matrix[i][j];
                subj++;
            }
            subi++;
        }
        det += (x % 2 == 0 ? 1 : -1) * matrix[0][x] * determinant(submatrix, n - 1);
    }

    return det;
}

vector<vector<double>> replaceColumn(vector<vector<double>> matrix,
    vector<double> constants,
    int col, int n) {
    vector<vector<double>> newMatrix = matrix;
    for (int i = 0; i < n; i++) {
        newMatrix[i][col] = constants[i];
    }
    return newMatrix;
}

bool solveCramer(const vector<vector<double>>& matrix,
    const vector<double>& constants,
    vector<double>& solutions) {
    int n = matrix.size();
    double mainDet = determinant(const_cast<vector<vector<double>>&>(matrix), n);

    if (fabs(mainDet) < 1e-10) {
        return false;
    }

    solutions.resize(n);
    for (int i = 0; i < n; i++) {
        vector<vector<double>> modifiedMatrix = replaceColumn(
            const_cast<vector<vector<double>>&>(matrix),
            const_cast<vector<double>&>(constants),
            i, n);
        double detI = determinant(modifiedMatrix, n);
        solutions[i] = detI / mainDet;
    }

    return true;
}

bool verifySolution(const vector<vector<double>>& matrix,
    const vector<double>& constants,
    const vector<double>& solutions) {
    int n = matrix.size();
    const double EPSILON = 1e-9;

    for (int i = 0; i < n; i++) {
        double sum = 0;
        for (int j = 0; j < n; j++) {
            sum += matrix[i][j] * solutions[j];
        }
        if (fabs(sum - constants[i]) > EPSILON) {
            return false;
        }
    }
    return true;
}