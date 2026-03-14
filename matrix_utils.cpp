#include "matrix_utils.h"
#include <iomanip>
#include <iostream>
#include <ostream>
#include <random>

using namespace std;

Matrix generate_matrix(int rows, int cols) {
    mt19937 gen(random_device{}());
    uniform_int_distribution<int> dist(-10, 10);
    Matrix matrix(rows, vector<int>(cols));
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) matrix[i][j] = dist(gen);
    }
    cout << "Matrix successfully generated!" << endl;
    return matrix;
}

void print_matrix(const Matrix& matrix) {
    for (const auto& row : matrix) {
        for (const auto& value : row) cout << setw(4) << value;
        cout << "\n";
    }
}

vector<int> flatten(const Matrix& matrix) {
    vector<int> flattened;
    for (const auto& row : matrix) {
        for (int val : row) {
            flattened.push_back(val);
        }
    }
    return flattened;
}