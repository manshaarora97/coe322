#include <iostream>
#include "web_lib.hpp"
using namespace std;

int main() {
  auto homepage = make_shared<Page>( "My Home Page",0 ); //shared page with no links 
  cout << "Homepage has no links yet:\n" << homepage->as_string() << '\n';

  auto utexas = make_shared<Page>( "University Home Page",1 ); //made two destination pages each with unique ID
  auto searchpage = make_shared<Page>( "google",2 );
  homepage->add_link(utexas);
  homepage->add_link(searchpage); //connecting the homepage with both pages and will print the update
  cout << homepage->as_string() << '\n';

  //simulating 20 random clicks starting from homepage 
  for ( int iclick=0; iclick<20; ++iclick ) {
    auto newpage = homepage->random_click();
    cout << "To: " << newpage->as_string() << '\n';
  }
  return 0;
}




