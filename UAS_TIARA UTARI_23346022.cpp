#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>

using namespace std;

// Fungsi untuk mencetak matriks (digunakan untuk debugging)
void printMatrix(const vector<vector<double> > &matrix, int n) { // Tambahkan spasi di antara ">>"
    for (int i = 0; i < n; i++) {
        for (int j = 0; j <= n; j++) {
            cout << setw(10) << fixed << setprecision(2) << matrix[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
}

// Fungsi untuk melakukan eliminasi Gauss
vector<double> gaussElimination(vector<vector<double> > matrix, int n) { // Tambahkan spasi di antara ">>"
    // Forward elimination
    for (int i = 0; i < n; i++) {
        // Pivoting: Cari elemen terbesar di kolom i
        int maxRow = i;
        for (int k = i + 1; k < n; k++) {
            if (fabs(matrix[k][i]) > fabs(matrix[maxRow][i])) {
                maxRow = k;
            }
        }

        // Tukar baris i dengan baris maxRow
        swap(matrix[i], matrix[maxRow]);

        // Normalisasi elemen pivot menjadi 1
        for (int j = i + 1; j <= n; j++) {
            matrix[i][j] /= matrix[i][i];
        }
        matrix[i][i] = 1.0;

        // Eliminasi elemen di bawah pivot
        for (int k = i + 1; k < n; k++) {
            double factor = matrix[k][i];
            for (int j = i; j <= n; j++) {
                matrix[k][j] -= factor * matrix[i][j];
            }
        }
    }

    // Back substitution
    vector<double> result(n);
    for (int i = n - 1; i >= 0; i--) {
        result[i] = matrix[i][n];
        for (int j = i + 1; j < n; j++) {
            result[i] -= matrix[i][j] * result[j];
        }
    }

    return result;
}

int main() {
    // Matriks augmented
    double data[3][4] = {
        {4, 2, 1, 22},
        {3, 1, 2, 16},
        {2, 3, 3, 22}
    };

    // Konversi array ke vector
    vector<vector<double> > matrix; // Tambahkan spasi di antara ">>"
    for (int i = 0; i < 3; i++) {
        vector<double> row;
        for (int j = 0; j < 4; j++) {
            row.push_back(data[i][j]);
        }
        matrix.push_back(row);
    }

    int n = matrix.size();

    cout << "Matriks augmented awal:" << endl;
    printMatrix(matrix, n);

    // Proses eliminasi Gauss
    vector<double> solution = gaussElimination(matrix, n);

    // Output hasil
    cout << "Solusi sistem persamaan adalah:" << endl;
    for (int i = 0; i < solution.size(); i++) {
        cout << "x" << (i + 1) << " = " << fixed << setprecision(2) << solution[i] << endl;
    }

    return 0;
}
