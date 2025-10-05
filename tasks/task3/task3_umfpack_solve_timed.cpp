#include <stdio.h>
#include <cmath>
#include <vector>
#include <iostream>
#include <iomanip>
#include "suitesparse/umfpack.h"
#include <chrono>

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
    int iterations = 10; 

    vector<int> Ap;
    vector<int> Ai;
    vector<double> Ax;
    vector<double> b(n, 2.0); 
    vector<double> x(n); 

    std::chrono::duration<double> t_sum;
    for (int r = 0; r < iterations; ++r) {
        Ap.reserve(n + 1);
        Ap.push_back(0);

        for (int j = 0; j < n; ++j) {
            if (j >= m) {
                Ai.push_back(j - m);
                Ax.push_back(-1.0);
            }

            if (j > 0) {
                Ai.push_back(j - 1);
                Ax.push_back(-1.0);
            }

            Ai.push_back(j);
            Ax.push_back(4.0);

            if (j < n - 1) {
                Ai.push_back(j + 1);
                Ax.push_back(-1.0);
            }

            if (j < n - m) {
                Ai.push_back(j + m);
                Ax.push_back(-1.0);
            }

            Ap.push_back(Ai.size());
        }

        double *null = (double *) NULL;
        void *Symbolic, *Numeric;

        auto t1 = std::chrono::high_resolution_clock::now();
        umfpack_di_symbolic(n, n, Ap.data(), Ai.data(), Ax.data(), &Symbolic, null, null);
        umfpack_di_numeric(Ap.data(), Ai.data(), Ax.data(), Symbolic, &Numeric, null, null);
        umfpack_di_free_symbolic(&Symbolic);
        umfpack_di_solve(UMFPACK_A, Ap.data(), Ai.data(), Ax.data(), x.data(), b.data(), Numeric, null, null);
        umfpack_di_free_numeric(&Numeric);
        auto t2 = std::chrono::high_resolution_clock::now();
        t_sum += t2 - t1;
    }

    cout << "Elapsed time: " << t_sum.count() << " s\n";
    return 0;



    return 0;
}

