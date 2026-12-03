// Homework 11: mosquito random walk with std::vector
#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include <chrono>
#include <cxxopts.hpp>
using namespace std;

// random step of length 1 in d dimensions
vector<float> random_step(int d) {
  static default_random_engine engine;
  uniform_real_distribution<float> dist(-1, 1);
  vector<float> step(d);
  float length = 0;
  for (int i = 0; i < d; i++) {
    step[i] = dist(engine);
    length += step[i] * step[i];
  }
  length = sqrt(length);
  for (int i = 0; i < d; i++)
    step[i] = step[i] / length;
  return step;
}

int main(int argc, char **argv) {
  cxxopts::Options options("walk_vec", "mosquito walk");
  options.add_options()
    ("n", "number of days", cxxopts::value<int>()->default_value("1000000"));
  auto result = options.parse(argc, argv);
  int n = result["n"].as<int>();

  int d = 3;
  vector<float> pos(d, 0.f);

  auto start = chrono::steady_clock::now();
  for (int day = 0; day < n; day++) {
    vector<float> step = random_step(d);
    for (int i = 0; i < d; i++)
      pos[i] += step[i];
  }
  auto stop = chrono::steady_clock::now();

  float dist2 = 0;
  for (int i = 0; i < d; i++)
    dist2 += pos[i] * pos[i];
  chrono::duration<double> time = stop - start;
  cout << "vector: " << n << " days, distance " << sqrt(dist2)
       << ", time " << time.count() << " s\n";
}
