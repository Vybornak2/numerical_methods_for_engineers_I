#include <iostream>
#include <petscvec.h>
#include <petscmat.h>
#include <petscksp.h>
#include <chrono>


int main(int argc,char **args) {
  CHKERRQ( PetscInitialize( &argc , &args , (char *)0 , 0 ) );
  const int n = 10000;
  const int m = static_cast<int>(sqrt(n));
  int iterations = 10;

  std::chrono::duration<double> t_sum;
  for (int r = 0; r < iterations; ++r) {

    Vec y;
    VecCreateMPI(PETSC_COMM_WORLD, PETSC_DECIDE, n, &y);
    VecSet(y, 2.0);

    Mat A;
    MatCreate(PETSC_COMM_WORLD, &A);
    MatSetSizes(A, PETSC_DECIDE, PETSC_DECIDE, n, n);
    MatSetFromOptions(A);
    MatSetUp(A);

    PetscInt istart, iend;
    MatGetOwnershipRange(A, &istart, &iend);
    for (int i=istart; i<iend; i++) {
        if (i>=m) MatSetValue(A, i, i-m, -1, INSERT_VALUES);
        if (i>0) MatSetValue(A, i, i-1, -1, INSERT_VALUES);
        MatSetValue(A, i, i, 4.0, INSERT_VALUES);
        if (i<n-1) MatSetValue(A, i, i+1, -1, INSERT_VALUES);
        if (i<n-m) MatSetValue(A, i, i+m, -1, INSERT_VALUES);
    }
    MatAssemblyBegin(A, MAT_FINAL_ASSEMBLY);
    MatAssemblyEnd(A, MAT_FINAL_ASSEMBLY);

    Vec x;  
    VecDuplicate(y, &x);

    KSP solver;
    KSPCreate(PETSC_COMM_WORLD, &solver);
    KSPSetOperators(solver, A, A);


    KSPSetType(solver, KSPCG);
    PC prec;
    KSPGetPC(solver,&prec);
    PCSetType(prec,PCJACOBI);

    KSPSetFromOptions(solver);
    KSPSetUp(solver);

    auto t1 = std::chrono::high_resolution_clock::now();
    KSPSolve(solver, y, x);
    auto t2 = std::chrono::high_resolution_clock::now();
    t_sum += t2 - t1;

    PetscScalar *x_array;
    PetscInt x_start, x_end, x_size;
    VecGetArray(x, &x_array);
    VecGetOwnershipRange(x, &x_start, &x_end);
    VecGetSize(x, &x_size);

    KSPDestroy(&solver);
    MatDestroy(&A);
    VecDestroy(&x);
    VecDestroy(&y);

  }

  CHKERRQ(PetscFinalize());
  std::cout << "Elapsed time: " << t_sum.count() << " s\n";
  return 0;
}
