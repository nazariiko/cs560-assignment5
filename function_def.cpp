#pragma once

#include <string>
#include <vector>
#include <memory>

class Expr;

struct FunctionDef {
  std::vector<std::string> params;
  std::shared_ptr<Expr> body;
};
