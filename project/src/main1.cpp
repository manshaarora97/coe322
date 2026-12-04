#include <iostream>
#include "web_lib.hpp"
using namespace std;

int main() {
  auto homepage = make_shared<Page>( "My Home Page",0 );
  cout << "Homepage has no links yet:\n" << homepage->as_string() << '\n';

  auto utexas = make_shared<Page>( "University Home Page",1 );
  auto searchpage = make_shared<Page>( "google",2 );
  homepage->add_link(utexas);
  homepage->add_link(searchpage);
  cout << homepage->as_string() << '\n';

  for ( int iclick=0; iclick<20; ++iclick ) {
    auto newpage = homepage->random_click();
    cout << "To: " << newpage->as_string() << '\n';
  }
  return 0;
}




