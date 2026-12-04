#pragma once
#include <string>
#include <vector>
#include <memory>
#include <random>

// one engine for the whole program (static, like in the random-numbers slides)
class generate {
private:
  static inline std::default_random_engine engine;
public:
  static int random_int( int lo,int hi ) {
    std::uniform_int_distribution<> ints(lo,hi);
    return ints(engine);
  };
  static double random_real() {
    std::uniform_real_distribution<double> reals(0.,1.);
    return reals(engine);
  };
};

class Page {
private:
  std::string name;
  int global_id;
  std::vector<std::shared_ptr<Page>> links;
public:
  Page( std::string name,int id ) : name(name),global_id(id) {};
  int global_ID() const { return global_id; };
  int number_of_links() const { return links.size(); };
  void add_link( std::shared_ptr<Page> other ) { links.push_back(other); };
  std::shared_ptr<Page> click( int i ) const { return links.at(i); };
  // returns nullptr if the page has no links
  std::shared_ptr<Page> random_click() const;
  std::string as_string() const;
};

class ProbabilityDistribution {
private:
  std::vector<double> probs;
public:
  ProbabilityDistribution( int n ) : probs(n,0.) {};
  int size() const { return probs.size(); };
  double& at( int i ) { return probs.at(i); };
  double at( int i ) const { return probs.at(i); };
  void set_random();
  void normalize();
  double sum() const;
  double distance( const ProbabilityDistribution& other ) const;
  int rank_of( int i ) const;   // 1 = highest probability
  std::string as_string() const;
};

class Web {
private:
  std::vector<std::shared_ptr<Page>> pages;
public:
  Web( int n );
  int number_of_pages() const { return pages.size(); };
  std::shared_ptr<Page> page( int i ) const { return pages.at(i); };
  const std::vector<std::shared_ptr<Page>>& all_pages() const { return pages; };
  std::shared_ptr<Page> add_page( std::string name );

  void create_random_links( int avglinks );
  std::shared_ptr<Page> random_walk( std::shared_ptr<Page> start,int steps ) const;

  // graph algorithms
  std::vector<int> distances_from( int v ) const;
  int diameter() const;
  bool fully_connected() const;

  // pagerank
  ProbabilityDistribution globalclick( const ProbabilityDistribution& current ) const;
  std::vector<std::vector<double>> adjacency_matrix() const;
  ProbabilityDistribution matrix_click
    ( const std::vector<std::vector<double>>& W,const ProbabilityDistribution& current ) const;
};
