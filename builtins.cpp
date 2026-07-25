#pragma once

#include <string>
#include <vector>
#include <cmath>
#include <algorithm>
#include <stdexcept>

double callBuiltin(const std::string& name, const std::vector<double>& args) {
  auto checkArgCount = [&](size_t expected) {
    if (args.size() != expected) {
      throw std::runtime_error("Function '" + name + "' expects " + std::to_string(expected) +
                                " argument(s), got " + std::to_string(args.size()));
    }
  };

  if (name == "pow") {
    checkArgCount(2);
    return std::pow(args[0], args[1]);
  }
  if (name == "abs") {
    checkArgCount(1);
    return std::fabs(args[0]);
  }
  if (name == "max") {
    checkArgCount(2);
    return std::max(args[0], args[1]);
  }
  if (name == "min") {
    checkArgCount(2);
    return std::min(args[0], args[1]);
  }

  throw std::runtime_error("Unknown function: '" + name + "'");
}
