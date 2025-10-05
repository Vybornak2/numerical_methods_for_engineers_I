import numpy as np

n = 1000
m = int(np.sqrt(n))

A = np.zeros((n, n))

for i in range(n):
    # A[i, i] = i + 1
    A[i, i] = 4
    if i > 0:
        A[i, i - 1] = -1
    if i < n - 1:
        A[i, i + 1] = -1
    if i >= m:
        A[i, i - m] = -1
    if i < n - m:
        A[i, i + m] = -1

eigenvalues, _ = np.linalg.eig(A)
eigenvalues = np.sort(eigenvalues)

# print('Matrix A:')
# print(A)
print('\nEigenvalues:')
for eigenvalue in eigenvalues[:10]:
    print(eigenvalue)
