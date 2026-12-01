// using template to update newton homework #5
// Quiz 12: templated 
#include <iostream>
#include <complex>
#include <cmath>

using std::cout;
using std::complex;

// T      : number type (float, double, complex<double>), given explicitly
// F, FP  : callable types for f and f', deduced from the arguments
template <typename T, typename F, typename FP>
T newton_root( F f, FP fprime, T x ) {
  for ( int it = 0; it < 100; it++ ) {
    T fx = f(x);
    if ( std::abs(fx) < 1.e-10 )   // abs works for real and complex
      return x;
    x = x - fx / fprime(x);
  }
  return x;                        // best value so far
}

int main() {
  // float: sqrt(2)
  cout << "sqrt 2 (float)  = "
       << newton_root<float>(
            [] (float x) { return x*x - 2; },
            [] (float x) { return 2*x; },
            1.0f )
       << '\n';

  // double: using square root (2)
  cout << "sqrt 2 (double) = "
       << newton_root<double>(
            [] (double x) { return x*x - 2; },
            [] (double x) { return 2*x; },
            1.0 )
       << '\n';

  // complex<double>: sqrt(-2), as in Exercise 5
  cout << "sqrt -2 = "
       << newton_root<complex<double>>(
            [] (complex<double> x) -> complex<double> {
              return x*x + static_cast<complex<double>>(2); },
            [] (complex<double> x) -> complex<double> {
              return x * static_cast<complex<double>>(2); },
            complex<double>{.1,.1} )
       << '\n';

  return 0;
}
