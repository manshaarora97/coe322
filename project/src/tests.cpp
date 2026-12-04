#include <iostream>
#include <cassert>
#include <cmath>
#include "web_lib.hpp"
using namespace std;

int main() {
  // probabilities sum to one after normalize and after a click
  Web internet(200);
  internet.create_random_links(3);
  ProbabilityDistribution p(200);
  p.set_random();
  assert( fabs(p.sum()-1.)<1.e-12 );
  assert( fabs(internet.globalclick(p).sum()-1.)<1.e-12 );

  // single link: all mass moves to the target
  Web small(3);
  small.page(0)->add_link( small.page(1) );
  small.page(1)->add_link( small.page(2) );
  small.page(2)->add_link( small.page(0) );
  ProbabilityDistribution q(3);
  q.at(0) = 1.;
  auto q1 = small.globalclick(q);
  assert( q1.at(1)==1. );

  // linked and matrix versions agree
  auto W = internet.adjacency_matrix();
  assert( internet.globalclick(p).distance( internet.matrix_click(W,p) )<1.e-12 );

  cout << "all tests passed\n";
  return 0;
}
