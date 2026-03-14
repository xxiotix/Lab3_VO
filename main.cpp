#include <iostream>
#include <mpi.h>
#include "matrix_utils.h"
#include "colors.h"

using namespace std;

int main(int argc, char **argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        cout << BOLD << BLUE << "Laboratory Work 3\n";
        cout << "Name: MPI\n";
        cout << "Group: DA-32\n";
        cout << "Student: Tarasenko Anastasia\n";
        cout << "Number " << (20 % 8) + 1 << endl << endl << RESET;
    }

    int n, m;

    if (rank == 0) {
        cout << "Enter the number of rows: "; cin >> n;
        cout << "Enter the number of columns: "; cin >> m;
    }

    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&m, 1, MPI_INT, 0, MPI_COMM_WORLD);

    double start_time = MPI_Wtime();

    if (n % size != 0) {
        if (rank == 0) {
            cerr << RED << "Invalid n: number of rows must be divisible by number of processes!\n" << RESET;
        }
        MPI_Finalize();
        return 1;
    }

    int rows_per_process = n / size;

    vector<int> flattened_matrix;
    if (rank == 0) {
        Matrix M = generate_matrix(n, m);
        cout << BOLD << GREEN << "\nOriginal matrix: " << RESET << endl;
        print_matrix(M);
        flattened_matrix = flatten(M);
    }

    vector<int> local_rows(rows_per_process * m);
    MPI_Scatter(flattened_matrix.data(), rows_per_process * m, MPI_INT, local_rows.data(),
        rows_per_process * m, MPI_INT, 0, MPI_COMM_WORLD
        );

    vector<int> local_counts(rows_per_process);
    for (int i = 0; i < rows_per_process; i++) {
        int count = 0;
        for (int j = 0; j < m; j++) {
            if (local_rows[i * m + j] < 0) {
                count++;
            }
        }
        local_counts[i] = count;
    }

    vector<int> all_counts;
    if (rank == 0) {
        all_counts.resize(n);
    }
    MPI_Gather(local_counts.data(), rows_per_process, MPI_INT,
               all_counts.data(), rows_per_process, MPI_INT,
               0, MPI_COMM_WORLD);

    int local_total = 0;
    for (int c : local_counts)
        local_total += c;

    int global_total = 0;
    MPI_Reduce(&local_total, &global_total, 1, MPI_INT,
               MPI_SUM, 0, MPI_COMM_WORLD);
    double end_time = MPI_Wtime();
    double local_time = end_time - start_time;

    vector<double> all_times;
    if (rank == 0) {
        all_times.resize(size);
    }
    MPI_Gather (&local_time, 1, MPI_DOUBLE, all_times.data(),
        1, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        cout << BOLD << YELLOW << "\nExecution time: \n" << RESET;
        double global_time = 0.0;
        for (int i = 0; i < size; i++) {
            cout << "Process " << i << ": " << YELLOW << all_times[i] << RESET << " sec\n";
            global_time = max(global_time, all_times[i]);
        }
        cout << "Total time: " << YELLOW << global_time << RESET << " sec\n";
    }

    if (rank == 0)
        cout << BOLD << GREEN << "\nTotal negatives in matrix: " << RESET << global_total << "\n";

    if (rank == 0) {
        cout << BOLD << GREEN << "\nNegative counts per row: \n" << RESET;
        for (int i = 0; i < n; i++) {
            cout << "Row " << i << ": " << all_counts[i] << " negative(s)\n";
        }
    }

    MPI_Finalize();
    return 0;
}