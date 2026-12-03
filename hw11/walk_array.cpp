// Homework 11: mosquito random walk with std::array
#include <iostream>
#include <array>
#include <random>
#include <cmath>
#include <chrono>
#include <cxxopts.hpp>
using namespace std;

const int d = 3;   // array size must be known at compile time

// random step of length 1
array<float, d> random_step() {
  static default_random_engine engine;
  uniform_real_distribution<float> dist(-1, 1);
  array<float, d> step;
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
  cxxopts::Options options("walk_array", "mosquito walk");
  options.add_options()
    ("n", "number of days", cxxopts::value<int>()->default_value("1000000"));
  auto result = options.parse(argc, argv);
  int n = result["n"].as<int>();

  array<float, d> pos = {0, 0, 0};

  auto start = chrono::steady_clock::now();
  for (int day = 0; day < n; day++) {
    array<float, d> step = random_step();
    for (int i = 0; i < d; i++)
      pos[i] += step[i];
  }
  auto stop = chrono::steady_clock::now();

  float dist2 = 0;
  for (int i = 0; i < d; i++)
    dist2 += pos[i] * pos[i];
  chrono::duration<double> time = stop - start;
  cout << "array: " << n << " days, distance " << sqrt(dist2)
       << ", time " << time.count() << " s\n";
}
