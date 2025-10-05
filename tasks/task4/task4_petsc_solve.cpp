#include <iostream>

#include <petscvec.h>
#include <petscmat.h>
#include <petscksp.h>

const int n = 10000;
const int m = static_cast<int>(sqrt(n));

int main(int argc,char **args)
{
  /* Inicializace */
  CHKERRQ( PetscInitialize( &argc , &args , (char *)0 , 0 ) );

  /* Vytvoreni vektoru a nastaveni jeho celkove velikosti na 100 000 a hodnot na 0 */
  Vec y;
  VecCreateMPI(PETSC_COMM_WORLD, PETSC_DECIDE, n, &y);
  VecSet(y, 2.0);

  // Vytvoreni matice o velkosti 100 000x100 000
  Mat A;
  MatCreate(PETSC_COMM_WORLD, &A);
  MatSetSizes(A, PETSC_DECIDE, PETSC_DECIDE, n, n);
  MatSetFromOptions(A);
  MatSetUp(A);

  // Nastaveni prvku na ... -1 ..... -1, 4, -1, ..... -1 ...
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

  // MatView(A, PETSC_VIEWER_STDOUT_WORLD);


  // Reseni soustavy Ax = y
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

  KSPSolve(solver, y, x);

  PetscScalar *x_array;
  PetscInt x_start, x_end, x_size;
  VecGetArray(x, &x_array);
  VecGetOwnershipRange(x, &x_start, &x_end);
  VecGetSize(x, &x_size);

  PetscInt num_values_to_print = std::min(10, x_size);
  for (PetscInt i = 0; i < num_values_to_print; ++i) {
      if (i >= x_start && i < x_end) {
          PetscPrintf(PETSC_COMM_WORLD, "x[%d] = %g\n", i, PetscRealPart(x_array[i - x_start]));
      }
  }

  VecRestoreArray(x, &x_array);

  KSPDestroy(&solver);
  MatDestroy(&A);
  VecDestroy(&x);
  VecDestroy(&y);

  CHKERRQ( PetscFinalize() );

  return 0;
}
