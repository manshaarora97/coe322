#include <iostream>
#include <cstdlib>
#include <chrono>
#include "web_lib.hpp"
using namespace std;

using myclock = std::chrono::high_resolution_clock;

// iterate globalclick until the change is below tol; returns iteration count
int converge( const Web& internet,ProbabilityDistribution& state,double tol ) {
  int iterations = 0;
  for (;;) {
    auto next = internet.globalclick(state);
    double change = next.distance(state);
    state = next;
    ++iterations;
    if (change<tol || iterations>10000) break;
  }
  return iterations; // Run PageRank/power iteration until the probability distribution converges within 1e-10
}

int main( int argc,char **argv ) {
  int netsize = 5000, avglinks = 5, nfake = 50;
  if (argc>1) netsize = atoi(argv[1]);
  if (argc>2) avglinks = atoi(argv[2]);
  if (argc>3) nfake = atoi(argv[3]);

  Web internet(netsize);
  internet.create_random_links(avglinks);

  // power iteration from a random start
  ProbabilityDistribution state(netsize);
  state.set_random();
  int iterations = converge( internet,state,1.e-10 );
  cout << "Converged in " << iterations << " iterations, sum="
       << state.sum() << '\n';

  // SEO experiment: pick a target and add fake pages linking to it
  int target = netsize/2;
  cout << "Target rank before: " << state.rank_of(target) << '\n';
  auto target_page = internet.page(target); //make n fake pages and record its initial ranking 
  for ( int f=0; f<nfake; ++f ) {
    auto fake = internet.add_page( "fake"+to_string(f) );
    fake->add_link(target_page);
  }
  ProbabilityDistribution state2( internet.number_of_pages() ); //I renitialized the new probabbility distribution for the network and recomputed the rank
  state2.set_random();
  converge( internet,state2,1.e-10 );
  cout << nfake << " fake pages: target rank " << state2.rank_of(target) << '\n';

  // timing: linked structure versus matrix
  ProbabilityDistribution a( internet.number_of_pages() ); //create random initial state vector
  a.set_random();

  auto start_time = myclock::now(); //timing the transition pointer based structure 
  auto b = internet.globalclick(a);
  auto duration = myclock::now()-start_time;
  cout << "linked click: "
       << std::chrono::duration_cast<std::chrono::microseconds>(duration).count()
       << " usec\n";

  auto W = internet.adjacency_matrix();
  start_time = myclock::now();
  auto c = internet.matrix_click(W,a);
  duration = myclock::now()-start_time;
  cout << "matrix click: "
       << std::chrono::duration_cast<std::chrono::microseconds>(duration).count()
       << " usec\n";
  cout << "difference between the two: " << b.distance(c) << '\n';
  return 0;
}
