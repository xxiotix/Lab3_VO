#ifndef LAB3_MPI_MATRIX_UTILS_H
#define LAB3_MPI_MATRIX_UTILS_H
#include <vector>

using namespace std;
using Matrix = vector<vector<int>>;

Matrix generate_matrix(int rows, int cols);
void print_matrix(const Matrix& matrix);
vector<int> flatten(const Matrix& matrix);

#endif //LAB3_MPI_MATRIX_UTILS_H