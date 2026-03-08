#pragma once
#include <random>

class Random {
public:
  explicit Random(uint32_t seed = std::random_device{}()) : rng(seed) {}

  float range(float a, float b) {
    std::uniform_real_distribution<float> dist(a, b);
    return dist(rng);
  }

private:
  std::mt19937 rng;
};