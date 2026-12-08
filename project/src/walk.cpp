#include <iostream>
#include <cstdlib>
#include "web_lib.hpp"
using namespace std;

int main( int argc,char **argv ) { //default network size and average links per page, override CLI args
  int netsize = 1000, avglinks = 5;
  if (argc>1) netsize = atoi(argv[1]);
  if (argc>2) avglinks = atoi(argv[2]);

  Web internet(netsize); //build random web graph with netsize pages and avg links average links per page 
  internet.create_random_links(avglinks);

  vector<int> landing_counts( internet.number_of_pages(),0 ); // track how many times each page is reached at the end of a random walk
  for ( auto page : internet.all_pages() )
    for ( int iwalk=0; iwalk<5; ++iwalk ) {
      auto endpage = internet.random_walk( page,2*avglinks );
      landing_counts.at( endpage->global_ID() )++; // random walk of length 2 * avglinks starting for 'page' 
    }

  int most = 0; // find highest number of walk landings that are recieved by any page 
  for ( int c : landing_counts )
    if (c>most) most = c;
  cout << "Most landings on one page: " << most << '\n';

  cout << "Fully connected: " << internet.fully_connected() << '\n';
  cout << "Diameter: " << internet.diameter() << '\n';
  return 0;
}
