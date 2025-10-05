from petsc4py import PETSc
import timeit
from copy import deepcopy


def create_matrix(n):
    # Create a PETSc matrix
    L = PETSc.Mat().createAIJ([n, n], nnz=5)
    L.setPreallocationNNZ([5, 5])

    m = int(n**0.5)
    for i in range(n):
        L.setValue(i, i, 4)
        if i > 0:
            L.setValue(i, i-1, -1)
        if i < n - 1:
            L.setValue(i, i+1, -1)
        if i >= m:
            L.setValue(i, i-m, -1)
        if i < n - m:
            L.setValue(i, i+m, -1)

    L.assemble()
    return L


def create_vector(n):
    b = PETSc.Vec().createSeq(n)
    b.set(2)
    return b


def print_fist_10(vector):
    print('\nFirst 10:')
    for i in range(10):
        print(vector[i])

def petsc_solve(L_original, b_original):
    L = deepcopy(L_original)
    b = deepcopy(b_original)
    ksp = PETSc.KSP().create()
    ksp.setOperators(L)
    ksp.solve(b, b)
    b_array = b.getArray()
    return b_array

n = 10000
iterations = 10
L = create_matrix(n)
b = create_vector(n)


# b_array = petsc_solve(L, b)
# print_fist_10(b_array)


t = timeit.timeit(lambda: petsc_solve(L, b), number=iterations)
print("Matrix size:", n)
print("Iterations:", iterations)
print("Execution time:", t)
