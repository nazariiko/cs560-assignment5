#include <iostream>
#include <string>

int main()
{
  std::string input;

  while (std::getline(std::cin, input)) {
    if (input == "exit" || input == "quit") {
      break;
    }

    if (input.empty()) {
      continue;
    }

    std::cout << "TODO: " << input << std::endl;
  }

  return 0;
}
