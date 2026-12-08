#include "web_lib.hpp"
#include <cmath>
using namespace std;

/*
 * Page
 */
shared_ptr<Page> Page::random_click() const {
  if (links.size()==0)
    return nullptr;
  return links.at( generate::random_int( 0,links.size()-1 ) );
};

string Page::as_string() const {
  string s = name + " ->";
  for ( auto l : links )
    s += " " + l->name;
  return s;
};

/*
 * ProbabilityDistribution
 */
void ProbabilityDistribution::set_random() {
  for ( auto& p : probs )
    p = generate::random_real();
  normalize();
};

double ProbabilityDistribution::sum() const {
  double s = 0.;
  for ( auto p : probs )
    s += p;
  return s;
};

void ProbabilityDistribution::normalize() {
  double s = sum();
  for ( auto& p : probs )
    p /= s;
};

// sum of absolute differences, used as convergence measure
double ProbabilityDistribution::distance( const ProbabilityDistribution& other ) const {
  double d = 0.;
  for ( int i=0; i<size(); ++i )
    d += fabs( probs.at(i)-other.probs.at(i) );
  return d;
};

int ProbabilityDistribution::rank_of( int i ) const {
  int rank = 1;
  for ( auto p : probs )
    if (p>probs.at(i))
      ++rank;
  return rank;
};

string ProbabilityDistribution::as_string() const {
  string s;
  for ( int i=0; i<size(); ++i )
    s += to_string(i) + ":" + to_string(probs.at(i)) + " ";
  return s;
};

/*
 * Web
 */
Web::Web( int n ) {
  for ( int i=0; i<n; ++i )
    pages.push_back( make_shared<Page>( "page"+to_string(i),i ) );
};

shared_ptr<Page> Web::add_page( string name ) {
  auto p = make_shared<Page>( name,pages.size() );
  pages.push_back(p);
  return p;
};

void Web::create_random_links( int avglinks ) {
  int n = pages.size();
  for ( auto p : pages ) {
    int nlinks = generate::random_int( 0,2*avglinks );
    for ( int l=0; l<nlinks; ++l ) {
      int target = generate::random_int( 0,n-1 );
      if (target!=p->global_ID())          // no links to yourself
        p->add_link( pages.at(target) );
    }
  }
};

// dead end: jump to a uniformly random page
shared_ptr<Page> Web::random_walk( shared_ptr<Page> current,int steps ) const {
  for ( int s=0; s<steps; ++s ) {
    auto next = current->random_click();
    if (next==nullptr)
      next = pages.at( generate::random_int( 0,pages.size()-1 ) );
    current = next;
  }
  return current;
};

// breadth-first search; distance -1 means unreachable
vector<int> Web::distances_from( int v ) const {
  vector<int> dist( pages.size(),-1 );
  dist.at(v) = 0;
  vector<int> current{v};
  int level = 0;
  while ( current.size()>0 ) {
    vector<int> next;
    for ( int i : current ) {
      auto p = pages.at(i);
      for ( int k=0; k<p->number_of_links(); ++k ) {
        int w = p->click(k)->global_ID();
        if (dist.at(w)<0) {
          dist.at(w) = level+1;
          next.push_back(w);
        }
      }
    }
    current = next;
    ++level;
  }
  return dist;
};

int Web::diameter() const {
  int diam = 0;
  for ( int v=0; v<number_of_pages(); ++v )
    for ( int d : distances_from(v) )
      if (d>diam) diam = d;
  return diam;
};

bool Web::fully_connected() const {
  for ( int v=0; v<number_of_pages(); ++v )
    for ( int d : distances_from(v) )
      if (d<0) return false;
  return true;
};

// one step of the Markov chain
ProbabilityDistribution Web::globalclick( const ProbabilityDistribution& current ) const {
  int n = pages.size();
  ProbabilityDistribution next(n);
  double dead_end_mass = 0.;
  for ( int i=0; i<n; ++i ) {
    double p = current.at(i);
    int k = pages.at(i)->number_of_links();
    if (k==0)
      dead_end_mass += p;
    else
      for ( int l=0; l<k; ++l )
        next.at( pages.at(i)->click(l)->global_ID() ) += p/k;
  }
  // dead ends spread their probability evenly over all pages
  for ( int j=0; j<n; ++j )
    next.at(j) += dead_end_mass/n;
  return next;
};

// W[i][j] = 1 if page i links to page j
vector<vector<double>> Web::adjacency_matrix() const {
  int n = pages.size();
  vector<vector<double>> W( n,vector<double>(n,0.) );
  for ( int i=0; i<n; ++i )
    for ( int l=0; l<pages.at(i)->number_of_links(); ++l )
      W.at(i).at( pages.at(i)->click(l)->global_ID() ) +=  1.;
  return W;
};

// same step as globalclick, but from the matrix
ProbabilityDistribution Web::matrix_click
    ( const vector<vector<double>>& W,const ProbabilityDistribution& current ) const {
  int n = pages.size();
  ProbabilityDistribution next(n);
  for ( int i=0; i<n; ++i ) {
    double rowsum = 0.;
    for ( int j=0; j<n; ++j )
      rowsum += W.at(i).at(j);
    for ( int j=0; j<n; ++j ) {
      if (rowsum==0.)
        next.at(j) += current.at(i)/n;
      else
        next.at(j) += current.at(i) * W.at(i).at(j) / rowsum;
    }
  }
  return next;
};
