#pragma once

#include <memory>
#include <string>
#include <utility>
#include <vector>
#include <stdexcept>

#include "token.cpp"
#include "ast.cpp"

class Parser {
public:
  explicit Parser(std::vector<Token> tokens) : tokens_(std::move(tokens)) {}

  bool isVarDecl() const {
    return tokens_[0].type == TokenType::KW_VAR;
  }

  std::pair<std::string, std::unique_ptr<Expr>> parseVarDecl() {
    expect(TokenType::KW_VAR, "'var'");
    if (peek().type != TokenType::IDENT) {
      throw std::runtime_error("Expected variable name after 'var'");
    }
    std::string name = peek().text;
    advance(); // переміщення позиції курсора по масиву токенів
    expect(TokenType::EQUALS, "'='");
    std::unique_ptr<Expr> value = parseExpr();
    expectEnd();
    return {name, std::move(value)};
  }

  bool isFuncDef() const {
    return tokens_[0].type == TokenType::KW_DEF;
  }

  std::pair<std::string, FunctionDef> parseFuncDef() {
    expect(TokenType::KW_DEF, "'def'");
    if (peek().type != TokenType::IDENT) {
      throw std::runtime_error("Expected function name after 'def'");
    }
    std::string name = peek().text;
    advance();

    expect(TokenType::LPAREN, "'('");
    std::vector<std::string> params;
    if (peek().type != TokenType::RPAREN) {
      params.push_back(expectIdent());
      while (peek().type == TokenType::COMMA) {
        advance();
        params.push_back(expectIdent());
      }
    }
    expect(TokenType::RPAREN, "')'");

    expect(TokenType::LBRACE, "'{'");
    std::shared_ptr<Expr> body = parseExpr();
    expect(TokenType::RBRACE, "'}'");
    expectEnd();

    FunctionDef fn{std::move(params), std::move(body)};
    return {name, std::move(fn)};
  }

  std::unique_ptr<Expr> parseExprStatement() {
    std::unique_ptr<Expr> expr = parseExpr();
    expectEnd();
    return expr;
  }

  std::unique_ptr<Expr> parseExpr() {
    std::unique_ptr<Expr> left = parseTerm();
    while (peek().type == TokenType::PLUS || peek().type == TokenType::MINUS) {
      char op = peek().type == TokenType::PLUS ? '+' : '-';
      advance();
      std::unique_ptr<Expr> right = parseTerm();
      left = std::make_unique<BinaryExpr>(op, std::move(left), std::move(right));
    }
    return left;
  }

private:
  std::vector<Token> tokens_;
  size_t pos_ = 0;

  const Token& peek() const {
    return tokens_[pos_];
  }

  const Token& advance() {
    const Token& token = tokens_[pos_];
    if (pos_ + 1 < tokens_.size()) {
      pos_++;
    }
    return token;
  }

  void expect(TokenType type, const std::string& what) {
    if (peek().type != type) {
      throw std::runtime_error("Expected " + what + " but got '" + peek().text + "'");
    }
    advance();
  }

  void expectEnd() {
    if (peek().type != TokenType::END) {
      throw std::runtime_error("Unexpected token: '" + peek().text + "'");
    }
  }

  std::string expectIdent() {
    if (peek().type != TokenType::IDENT) {
      throw std::runtime_error("Expected identifier but got '" + peek().text + "'");
    }
    std::string name = peek().text;
    advance();
    return name;
  }

  std::unique_ptr<Expr> parseTerm() {
    std::unique_ptr<Expr> left = parseFactor();
    while (peek().type == TokenType::STAR || peek().type == TokenType::SLASH) {
      char op = peek().type == TokenType::STAR ? '*' : '/';
      advance();
      std::unique_ptr<Expr> right = parseFactor();
      left = std::make_unique<BinaryExpr>(op, std::move(left), std::move(right));
    }
    return left;
  }

  std::unique_ptr<Expr> parseFactor() {
    const Token& token = peek();

    if (token.type == TokenType::MINUS) {
      advance();
      return std::make_unique<UnaryExpr>(parseFactor());
    }

    if (token.type == TokenType::NUMBER) {
      advance();
      return std::make_unique<NumberExpr>(token.number);
    }

    if (token.type == TokenType::IDENT) {
      std::string name = token.text;
      advance();
      if (peek().type == TokenType::LPAREN) {
        return parseCall(name);
      }
      return std::make_unique<VariableExpr>(name);
    }

    if (token.type == TokenType::LPAREN) {
      advance();
      std::unique_ptr<Expr> inner = parseExpr();
      expect(TokenType::RPAREN, "')'");
      return inner;
    }

    throw std::runtime_error("Unexpected token: '" + token.text + "'");
  }

  std::unique_ptr<Expr> parseCall(const std::string& name) {
    expect(TokenType::LPAREN, "'('");
    std::vector<std::unique_ptr<Expr>> args;
    if (peek().type != TokenType::RPAREN) {
      args.push_back(parseExpr());
      while (peek().type == TokenType::COMMA) {
        advance();
        args.push_back(parseExpr());
      }
    }
    expect(TokenType::RPAREN, "')'");
    return std::make_unique<CallExpr>(name, std::move(args));
  }
};
