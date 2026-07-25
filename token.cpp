#pragma once

#include <string>
#include <vector>
#include <stdexcept>
#include <cctype>

enum class TokenType {
  NUMBER,
  IDENT,
  PLUS,
  MINUS,
  STAR,
  SLASH,
  LPAREN,
  RPAREN,
  LBRACE,
  RBRACE,
  COMMA,
  EQUALS,
  KW_VAR,
  KW_DEF,
  END
};

struct Token {
  TokenType type;
  std::string text;
  double number = 0.0;
};

class Lexer {
public:
  explicit Lexer(const std::string& source) : source_(source) {}

  std::vector<Token> tokenize() {
    std::vector<Token> tokens;
    while (pos_ < source_.size()) {
      char c = source_[pos_];

      if (std::isspace(static_cast<unsigned char>(c))) {
        pos_++;
        continue;
      }

      if (std::isdigit(static_cast<unsigned char>(c))) {
        tokens.push_back(readNumber());
        continue;
      }

      if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
        tokens.push_back(readIdentifier());
        continue;
      }

      tokens.push_back(readSymbol());
    }

    tokens.push_back({TokenType::END, ""});
    return tokens;
  }

private:
  std::string source_;
  size_t pos_ = 0;

  Token readNumber() {
    size_t start = pos_;
    while (pos_ < source_.size() &&
           (std::isdigit(static_cast<unsigned char>(source_[pos_])) || source_[pos_] == '.')) {
      pos_++;
    }
    std::string text = source_.substr(start, pos_ - start);
    Token token{TokenType::NUMBER, text};
    token.number = std::stod(text);
    return token;
  }

  Token readIdentifier() {
    size_t start = pos_;
    while (pos_ < source_.size() &&
           (std::isalnum(static_cast<unsigned char>(source_[pos_])) || source_[pos_] == '_')) {
      pos_++;
    }
    std::string text = source_.substr(start, pos_ - start);

    if (text == "var") {
      return {TokenType::KW_VAR, text};
    }
    if (text == "def") {
      return {TokenType::KW_DEF, text};
    }
    return {TokenType::IDENT, text};
  }

  Token readSymbol() {
    char c = source_[pos_];
    pos_++;
    switch (c) {
      case '+': return {TokenType::PLUS, "+"};
      case '-': return {TokenType::MINUS, "-"};
      case '*': return {TokenType::STAR, "*"};
      case '/': return {TokenType::SLASH, "/"};
      case '(': return {TokenType::LPAREN, "("};
      case ')': return {TokenType::RPAREN, ")"};
      case '{': return {TokenType::LBRACE, "{"};
      case '}': return {TokenType::RBRACE, "}"};
      case ',': return {TokenType::COMMA, ","};
      case '=': return {TokenType::EQUALS, "="};
      default:
        throw std::runtime_error(std::string("Unexpected character: ") + c);
    }
  }
};

std::string tokenTypeName(TokenType type) {
  switch (type) {
    case TokenType::NUMBER: return "NUMBER";
    case TokenType::IDENT: return "IDENT";
    case TokenType::PLUS: return "PLUS";
    case TokenType::MINUS: return "MINUS";
    case TokenType::STAR: return "STAR";
    case TokenType::SLASH: return "SLASH";
    case TokenType::LPAREN: return "LPAREN";
    case TokenType::RPAREN: return "RPAREN";
    case TokenType::LBRACE: return "LBRACE";
    case TokenType::RBRACE: return "RBRACE";
    case TokenType::COMMA: return "COMMA";
    case TokenType::EQUALS: return "EQUALS";
    case TokenType::KW_VAR: return "KW_VAR";
    case TokenType::KW_DEF: return "KW_DEF";
    case TokenType::END: return "END";
  }
  return "UNKNOWN";
}
