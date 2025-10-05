#include <iostream>
#include <lapacke.h>
#include <iomanip>
#include <algorithm>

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

void printFirstTen(double *wr)
{
    cout << "\nEigenvalues:" << endl;
    for (int i = 0; i < 10; i++)
    {
        cout << wr[i] << endl;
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

int main()
{
    int n = 1000;
    int m = static_cast<int>(sqrt(n));

    Matrix A(n, n);
    for (size_t i=0; i<n; i++) {
        for (size_t j=0; j<n; j++) {
            A[i][j] = 0.0;
        }
    }

    for (size_t i=0; i<n; i++) {
        A[i][i] = 4.0;
        if (i > 0) A[i][i - 1] = -1.0;
        if (i < n - 1) A[i][i + 1] = -1.0;
        if (i >= m) A[i][i - m] = -1.0;
        if (i < n - m) A[i][i + m] = -1.0;
    }

    // for (size_t i=0; i<n; i++) { A[i][i] = i + 1; }

    // printMatrix(n, A);

    char jobvl = 'N';
    char jobvr = 'N';
    int lda = n;
    int info;

    double* wr = new double[n];
    double* wi = new double[n];
    double* work = new double[4*n]; 

    info = LAPACKE_dgeev(LAPACK_ROW_MAJOR, jobvl, jobvr, n, A.data(), lda, wr, wi, nullptr, lda, nullptr, lda);


    if (info > 0) {
        cout << "The algorithm failed to compute eigenvalues." << endl;
    } else {
        std::sort(wr, wr + n);
        printFirstTen(wr);
    }


    delete[] wr;
    delete[] wi;
    delete[] work;

    return 0;
}

