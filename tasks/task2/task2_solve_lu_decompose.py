import numpy as np
import timeit
from scipy.sparse import diags
from scipy.sparse.linalg import splu


def create_sparse_matrix(n):
    m = int(np.sqrt(n))
    diagonal = 4 * np.ones(n)
    off_diagonal = -1 * np.ones(n-1)
    far_off_diagonal = -1 * np.ones(n-m)

    diagonals = [diagonal, off_diagonal, off_diagonal, far_off_diagonal, far_off_diagonal]
    offsets = [0, 1, -1, m, -m]

    return diags(diagonals, offsets, format='csc')


def print_matrix(sparse_matrix):
    dense_matrix = sparse_matrix.toarray()
    print('\nMatrix:')
    print(dense_matrix)


def print_fist_10(vector):
    print('\nFirst 10:')
    for i in range(10):
        print(vector[i])


def lu_solve(A, b):
    lu = splu(A)
    x = lu.solve(b)
    return x


n = 10000
iterations = 10
A = create_sparse_matrix(n)
b = np.full(n, 2)

# print_matrix(A)

# x = lu_solve(A, b)
# print_fist_10(x)

# Measure time
t = timeit.timeit(lambda: lu_solve(A, b), number=iterations)
print("Matrix size:", n)
print("Iterations:", iterations)
print("Execution time:", t)



