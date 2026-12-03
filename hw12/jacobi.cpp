// jacobi.cpp -- Exercise 2: Jacobi method with Eigen
#include <Eigen/Dense>
#include <iostream>
#include <cmath>
using namespace Eigen;
using namespace std;

// Build a test matrix of size n.
// The off-diagonal entries get smaller the further away from the diagonal
// they are. The diagonal entry is "dominance" times the sum of the other
// entries in that row, so dominance > 1 means diagonally dominant.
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

// Version 1: one Jacobi step, written with plain indices.
// x_new(i) = ( f(i) - sum_{j != i} A(i,j)*x(j) ) / A(i,i)
VectorXd jacobi_loops(const MatrixXd &A, const VectorXd &f, const VectorXd &x) {
  int n = A.rows();
  VectorXd xnew(n);
  for (int i = 0; i < n; i++) {
    double s = f(i);
    for (int j = 0; j < n; j++) {
      if (j != i)
        s -= A(i, j) * x(j);
    }
    xnew(i) = s / A(i, i);
  }
  return xnew;
}

// Version 2: same step, but using block to take pieces of a row.
// The sum over j != i is split in two parts: j < i and j > i.
VectorXd jacobi_block(const MatrixXd &A, const VectorXd &f, const VectorXd &x) {
  int n = A.rows();
  VectorXd xnew(n);
  for (int i = 0; i < n; i++) {
    // part left of the diagonal: row i, columns 0..i-1
    double left  = A.row(i).head(i).dot(x.head(i));
    // part right of the diagonal: row i, columns i+1..n-1
    double right = A.row(i).tail(n - i - 1).dot(x.tail(n - i - 1));
    xnew(i) = (f(i) - left - right) / A(i, i);
  }
  return xnew;
}

int main() {

  // ---- Part 1: a few steps, check that both versions agree ----
  int n = 10;
  MatrixXd A = make_matrix(n, 2.0);

  // choose the exact solution ourselves, then compute the right hand side
  VectorXd exact(n);
  for (int i = 0; i < n; i++)
    exact(i) = i + 1;
  VectorXd f = A * exact;

  VectorXd x1 = VectorXd::Zero(n);   // starting guess for version 1
  VectorXd x2 = VectorXd::Zero(n);   // starting guess for version 2
  for (int step = 1; step <= 5; step++) {
    x1 = jacobi_loops(A, f, x1);
    x2 = jacobi_block(A, f, x2);
    cout << "step " << step
         << ": error = " << (x1 - exact).norm() / exact.norm()
         << ", difference between versions = " << (x1 - x2).norm() << '\n';
  }

  // ---- Part 2: how many iterations until the error is small? ----
  double tol = 1e-8;
  int maxit = 100000;   // give up after this many steps

  cout << "\nIterations needed to get the relative error below " << tol << '\n';
  cout << "size  dominance  iterations\n";

  int sizes[] = {10, 20, 40, 80};
  double dominances[] = {1.1, 1.5, 2.0, 4.0};

  for (int s = 0; s < 4; s++) {
    for (int d = 0; d < 4; d++) {
      int size = sizes[s];
      double dom = dominances[d];

      MatrixXd B = make_matrix(size, dom);
      VectorXd ex(size);
      for (int i = 0; i < size; i++)
        ex(i) = i + 1;
      VectorXd rhs = B * ex;

      // start from zero and iterate until close enough
      VectorXd x = VectorXd::Zero(size);
      int its = 0;
      while ((x - ex).norm() / ex.norm() > tol && its < maxit) {
        x = jacobi_block(B, rhs, x);
        its++;
      }
      cout << size << "    " << dom << "    " << its << '\n';
    }
  }
  return 0;
}
