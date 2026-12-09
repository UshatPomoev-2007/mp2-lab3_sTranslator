#include <iostream>
#include <string>
#include "translator.h"

int main() {
    std::cout << "Enter expression or exit" << "\n";
    std::string line;
    while (true) {
        std::cout << "> "; 
        if (!std::getline(std::cin, line)) {
            break; 
        }
        if (line == "exit" || line == "quit") {
            break;
        }
        if (line.empty()) {
            continue;
        }
        auto result = evaluateExpression(line);
        if (result.has_value()) {
            std::cout << "Result: " << *result << "\n";
        }
        else {
            std::cout << "Error!" << "\n";
        }
    }

    std::cout << "END" << "\n";
}