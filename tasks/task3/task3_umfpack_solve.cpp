#include <stdio.h>
#include <cmath>
#include <vector>
#include <iostream>
#include <iomanip>
#include "suitesparse/umfpack.h"

using namespace std;

void printMatrix(int n, std::vector<int> &Ap, std::vector<int> &Ai, std::vector<double> &Ax)
{
    cout << "Constructed Matrix:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int index = -1;
            for (int k = Ap[j]; k < Ap[j + 1]; k++) {
                if (Ai[k] == i) {
                    index = k;
                    break;
                }
            }
            if (index != -1) {
                cout << setw(4) << Ax[index];
            }
            else {
                cout << setw(4) << "0";
            }
        }
        cout << endl;
    }
}

void printFirstTen(double *array)
{
    for (int i = 0; i < 10; i++)
    {
        cout << array[i] << endl;
    }
}

int main(void) {
    int n = 10000;
    int m = static_cast<int>(sqrt(n));

    vector<int> Ap;
    vector<int> Ai;
    vector<double> Ax;
    vector<double> b(n, 2.0); 
    vector<double> x(n); 

    Ap.reserve(n + 1);
    Ap.push_back(0);

    for (int j = 0; j < n; ++j) {
        // Upper distant diagonal (L(j - m, j) = -1)
        if (j >= m) {
            Ai.push_back(j - m);
            Ax.push_back(-1.0);
        }

        // Lower immediate diagonal (L(j - 1, j) = -1)
        if (j > 0) {
            Ai.push_back(j - 1);
            Ax.push_back(-1.0);
        }

        // Main diagonal (L(j, j) = 4)
        Ai.push_back(j);
        Ax.push_back(4.0);

        // Upper immediate diagonal (L(j + 1, j) = -1)
        if (j < n - 1) {
            Ai.push_back(j + 1);
            Ax.push_back(-1.0);
        }

        // Lower distant diagonal (L(j + m, j) = -1)
        if (j < n - m) {
            Ai.push_back(j + m);
            Ax.push_back(-1.0);
        }

        Ap.push_back(Ai.size());
    }

    // printMatrix(n, Ap, Ai, Ax);

    double *null = (double *) NULL;
    void *Symbolic, *Numeric;

    umfpack_di_symbolic(n, n, Ap.data(), Ai.data(), Ax.data(), &Symbolic, null, null);
    umfpack_di_numeric(Ap.data(), Ai.data(), Ax.data(), Symbolic, &Numeric, null, null);
    umfpack_di_free_symbolic(&Symbolic);
    umfpack_di_solve(UMFPACK_A, Ap.data(), Ai.data(), Ax.data(), x.data(), b.data(), Numeric, null, null);
    umfpack_di_free_numeric(&Numeric);

    cout << "\nSolution:" << endl;
    printFirstTen(x.data());

    return 0;
}

