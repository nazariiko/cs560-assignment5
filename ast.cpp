#pragma once

#include <memory>
#include <string>
#include <vector>
#include <stdexcept>

#include "environment.cpp"

double callBuiltin(const std::string& name, const std::vector<double>& args);

class Expr {
public:
  virtual ~Expr() = default;
  virtual double eval(Environment& env) const = 0;
};

class NumberExpr : public Expr {
public:
  explicit NumberExpr(double value) : value_(value) {}

  double eval(Environment&) const override {
    return value_;
  }

private:
  double value_;
};

class VariableExpr : public Expr {
public:
  explicit VariableExpr(std::string name) : name_(std::move(name)) {}

  double eval(Environment& env) const override {
    return env.getVar(name_);
  }

  const std::string& name() const {
    return name_;
  }

private:
  std::string name_;
};

class BinaryExpr : public Expr {
public:
  BinaryExpr(char op, std::unique_ptr<Expr> lhs, std::unique_ptr<Expr> rhs)
      : op_(op), lhs_(std::move(lhs)), rhs_(std::move(rhs)) {}

  double eval(Environment& env) const override {
    double l = lhs_->eval(env);
    double r = rhs_->eval(env);
    switch (op_) {
      case '+': return l + r;
      case '-': return l - r;
      case '*': return l * r;
      case '/':
        if (r == 0.0) {
          throw std::runtime_error("Division by zero");
        }
        return l / r;
      default:
        throw std::runtime_error(std::string("Unknown operator: ") + op_);
    }
  }

private:
  char op_;
  std::unique_ptr<Expr> lhs_;
  std::unique_ptr<Expr> rhs_;
};

class UnaryExpr : public Expr {
public:
  explicit UnaryExpr(std::unique_ptr<Expr> operand) : operand_(std::move(operand)) {}

  double eval(Environment& env) const override {
    return -operand_->eval(env);
  }

private:
  std::unique_ptr<Expr> operand_;
};

class CallExpr : public Expr {
public:
  CallExpr(std::string callee, std::vector<std::unique_ptr<Expr>> args)
      : callee_(std::move(callee)), args_(std::move(args)) {}

  double eval(Environment& env) const override {
    if (callee_ == "integral") {
      return evalIntegral(env);
    }

    std::vector<double> values;
    values.reserve(args_.size());
    for (const auto& arg : args_) {
      values.push_back(arg->eval(env));
    }
    return dispatch(callee_, values, env);
  }

private:
  std::string callee_;
  std::vector<std::unique_ptr<Expr>> args_;

  static double dispatch(const std::string& name, const std::vector<double>& values, Environment& env) {
    if (env.hasFunc(name)) {
      const FunctionDef& fn = env.getFunc(name);
      if (fn.params.size() != values.size()) {
        throw std::runtime_error("Function '" + name + "' expects " +
                                  std::to_string(fn.params.size()) + " argument(s), got " +
                                  std::to_string(values.size()));
      }
      Environment callEnv(&env);
      for (size_t i = 0; i < fn.params.size(); ++i) {
        callEnv.defineVar(fn.params[i], values[i]);
      }
      return fn.body->eval(callEnv);
    }
    return callBuiltin(name, values);
  }

  double evalIntegral(Environment& env) const {
    if (args_.size() != 3) {
      throw std::runtime_error("Function 'integral' expects 3 argument(s), got " +
                                std::to_string(args_.size()));
    }

    const auto* fnRef = dynamic_cast<const VariableExpr*>(args_[0].get());
    if (fnRef == nullptr) {
      throw std::runtime_error("First argument to 'integral' must be a function name");
    }
    const std::string& fname = fnRef->name();
    double a = args_[1]->eval(env);
    double b = args_[2]->eval(env);

    auto callF = [&](double x) {
      return dispatch(fname, std::vector<double>{x}, env);
    };

    const int n = 1000;
    double h = (b - a) / n;
    double sum = 0.5 * (callF(a) + callF(b));
    for (int i = 1; i < n; ++i) {
      sum += callF(a + i * h);
    }
    return sum * h;
  }
};
