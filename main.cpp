#include <iostream>
#include <string>

#include "token.cpp"
#include "environment.cpp"
#include "ast.cpp"
#include "builtins.cpp"
#include "parser.cpp"

int main()
{
  std::string input;
  Environment env;

  while (std::getline(std::cin, input)) {
    if (input == "exit" || input == "quit") {
      break;
    }

    if (input.empty()) {
      continue;
    }

    try {
      Lexer lexer(input);
      std::vector<Token> tokens = lexer.tokenize();
      Parser parser(tokens);

      if (parser.isVarDecl()) {
        auto [name, valueExpr] = parser.parseVarDecl();
        double value = valueExpr->eval(env);
        env.defineVar(name, value);
      } else if (parser.isFuncDef()) {
        auto [name, fn] = parser.parseFuncDef();
        env.defineFunc(name, std::move(fn));
      } else {
        std::unique_ptr<Expr> expr = parser.parseExprStatement();
        std::cout << expr->eval(env) << std::endl;
      }
    } catch (const std::exception& e) {
      std::cout << "Error: " << e.what() << std::endl;
    }
  }

  return 0;
}
