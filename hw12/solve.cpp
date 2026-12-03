// solve.cpp -- Exercise 3: solving Ax = b two ways with Eigen
#include <Eigen/Dense>
#include <iostream>
#include <cmath>
using namespace Eigen;
using namespace std;

// Same test matrix as in jacobi.cpp:
// diagonal = dominance * (sum of the other entries in the row)
MatrixXd make_matrix(int n, double dominance) {
  MatrixXd A(n, n);
  for (int i = 0; i < n; i++) {
    double rowsum = 0.;
    for (int j = 0; j < n; j++) {
      if (j != i) {
        A(i, j) = 1. / (1 + abs(i - j));
        rowsum += A(i, j);
      }
    }
    A(i, i) = dominance * rowsum;
  }
  return A;
}

int main() {
  int sizes[] = {10, 50, 100, 200};
  double dominances[] = {1.01, 1.1, 2.0, 10.0};

  cout << "size  dominance  condition  err(inverse)  err(LU)\n";

  for (int s = 0; s < 4; s++) {
    for (int d = 0; d < 4; d++) {
      int n = sizes[s];
      double dom = dominances[d];

      MatrixXd A = make_matrix(n, dom);

      // we know the exact solution, so we can measure the error
      VectorXd exact(n);
      for (int i = 0; i < n; i++)
        exact(i) = i + 1;
      VectorXd rhs = A * exact;

      // Method 1: multiply by the inverse
      // (I use VectorXd instead of auto so the result is really computed here)
      VectorXd sol1 = A.inverse() * rhs;

      // Method 2: LU factorization (Gaussian elimination), then solve
      PartialPivLU<MatrixXd> LU(A);
      VectorXd sol2 = LU.solve(rhs);

      // Condition number = largest singular value / smallest singular value
      JacobiSVD<MatrixXd> svd(A);
      VectorXd sigmas = svd.singularValues();
      double cond = sigmas(0) / sigmas(n - 1);

      // relative error of both solutions
      double err1 = (sol1 - exact).norm() / exact.norm();
      double err2 = (sol2 - exact).norm() / exact.norm();

      cout << n << "    " << dom << "    " << cond
           << "    " << err1 << "    " << err2 << '\n';
    }
  }
  return 0;
}
