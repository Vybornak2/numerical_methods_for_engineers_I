import numpy as np
import timeit

def create_matrix(n):
    A = np.zeros((n, n))
    m = int(np.sqrt(n))
    for i in range(n):
        A[i, i] = 4
        if i < n - 1:
            A[i, i + 1] = A[i + 1, i] = -1
        if i <= n - m - 1:
            A[i, i + m] = A[i + m, i] = -1
    return A

def print_fist_10(vector):
    print('\nFirst 10:')
    for i in range(10):
        print(vector[i])

n = 10000
iterations = 10
A = create_matrix(n)
b = np.full(n, 2)

# print(A)

# x = np.linalg.solve(A, b)
# print_fist_10(x)

# Measure time
t = timeit.timeit(lambda: np.linalg.solve(A, b), number=iterations)
print("Matrix size:", n)
print("Iterations:", iterations)
print("Execution time:", t)






