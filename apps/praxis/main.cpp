#include <agxx/math/stats.hpp>

#include <iostream>
#include <vector>

int main() {
  const std::vector<double> values{1.0, 2.0, 3.0, 4.0};

  const auto average = agxx::math::mean(values);
  if (!average) {
    return 1;
  }

  std::cout << *average << '\n';
}
