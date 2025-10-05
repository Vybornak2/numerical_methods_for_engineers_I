#include <iostream>
#include <lapacke.h>
#include <iomanip>
#include <algorithm>
#include <chrono>

using namespace std;

class Matrix {
public:
    Matrix(size_t rows, size_t cols):
    rows_(rows),
    cols_(cols)
    { data_ = new double[rows*cols]; }

    ~Matrix() { delete[] data_; }

    size_t rows() const { return rows_; }
    size_t cols() const { return cols_; }
    size_t lda() const { return cols_; }

    double* data() { return data_; }

    double* operator[](int row) { return data_ + row*lda(); }

private:
    size_t rows_;
    size_t cols_;
    double* data_;
};

void printFirstTen(double *array)
{
    for (int i = 0; i < 10; i++)
    {
        cout << array[i] << endl;
    }
}

void printMatrix(int n, Matrix &A) {
    cout << "\nMatrix:" << endl;
    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < n; j++) {
            cout << setw(5) << A[i][j] << " ";
        }
        cout << endl;
    }
}

int main() {
    int n = 10000;
    int m = static_cast<int>(sqrt(n));
    int iterations = 10; 

    std::chrono::duration<double> t_sum;
    for (int r = 0; r < iterations; ++r) {
        double* y = new double[n];
        int* ipiv = new int[n];
        Matrix A(n, n);

        for (size_t i=0; i<n; i++) {
            for (size_t j=0; j<n; j++) {
                A[i][j] = 0.0;
                y[i] = 2.0;
            }
        }

        for (size_t i=0; i<n; i++) {
            A[i][i] = 4.0;
            if (i > 0) A[i][i - 1] = -1.0;
            if (i < n - 1) A[i][i + 1] = -1.0;
            if (i >= m) A[i][i - m] = -1.0;
            if (i < n - m) A[i][i + m] = -1.0;
        }

        char jobvl = 'N';
        char jobvr = 'N';
        int lda = n;

        auto t1 = std::chrono::high_resolution_clock::now();
        int info = LAPACKE_dgesv(LAPACK_ROW_MAJOR, A.rows(), 1, A.data(), A.lda(), ipiv, y, 1);
        auto t2 = std::chrono::high_resolution_clock::now();
        t_sum += t2 - t1;

        delete[] ipiv;
        delete[] y;
    }

    cout << "Elapsed time: " << t_sum.count() << " s\n";
    return 0;
}

