#include <iostream>
#include <cstdlib>
#include "web_lib.hpp"
using namespace std;

int main( int argc,char **argv ) {
  int netsize = 1000, avglinks = 5;
  if (argc>1) netsize = atoi(argv[1]);
  if (argc>2) avglinks = atoi(argv[2]);

  Web internet(netsize);
  internet.create_random_links(avglinks);

  vector<int> landing_counts( internet.number_of_pages(),0 );
  for ( auto page : internet.all_pages() )
    for ( int iwalk=0; iwalk<5; ++iwalk ) {
      auto endpage = internet.random_walk( page,2*avglinks );
      landing_counts.at( endpage->global_ID() )++;
    }

  int most = 0;
  for ( int c : landing_counts )
    if (c>most) most = c;
  cout << "Most landings on one page: " << most << '\n';

  cout << "Fully connected: " << internet.fully_connected() << '\n';
  cout << "Diameter: " << internet.diameter() << '\n';
  return 0;
}
