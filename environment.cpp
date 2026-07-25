#pragma once

#include <string>
#include <unordered_map>
#include <stdexcept>

#include "function_def.cpp"

class Environment {
public:
  explicit Environment(Environment* parent = nullptr) : parent_(parent) {}

  void defineVar(const std::string& name, double value) {
    if (variables_.count(name) > 0) {
      throw std::runtime_error("Variable '" + name + "' is already defined and cannot be reassigned");
    }
    variables_[name] = value;
  }

  double getVar(const std::string& name) const {
    auto it = variables_.find(name);
    if (it != variables_.end()) {
      return it->second; // якщо знайшли, то повертаємо double значення
    }
    if (parent_ != nullptr) {
      return parent_->getVar(name); // рекурсивно ідем шукати змінну вище в lexical scope
    }
    throw std::runtime_error("Undefined variable: '" + name + "'");
  }

  void defineFunc(const std::string& name, FunctionDef def) {
    functions_[name] = std::move(def);
  }

  bool hasFunc(const std::string& name) const {
    if (functions_.count(name) > 0) {
      return true;
    }
    return parent_ != nullptr && parent_->hasFunc(name);
  }

  const FunctionDef& getFunc(const std::string& name) const {
    auto it = functions_.find(name);
    if (it != functions_.end()) {
      return it->second;
    }
    if (parent_ != nullptr) {
      return parent_->getFunc(name);
    }
    throw std::runtime_error("Undefined function: '" + name + "'");
  }

private:
  Environment* parent_; // вкладеність lexical scope
  std::unordered_map<std::string, double> variables_;
  std::unordered_map<std::string, FunctionDef> functions_;
};
