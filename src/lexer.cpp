#include "token.h"
#include <vector>
#include <string>
#include <optional>
#include <cctype> // для std::isdigit и std::isspace
using TT = TokenType;
std::optional<std::vector<Token>> lexer(const std::string& s) {
    std::vector<Token> tokens;
    size_t i = 0;
    while (i < s.length()) {
        char c = s[i];
        if (std::isspace((unsigned char)(c))) {
            i++;
            continue;
        }
        if (std::isdigit((unsigned char)(c)) || c == '.') {
            size_t start = i;
            bool has_dot = false;
            while (i < s.length() && (std::isdigit((unsigned char)(s[i])) || s[i] == '.')) {
                if (s[i] == '.') {
                    if (has_dot) {
                        return std::nullopt; 
                    }
                    has_dot = true;
                }
                i++;
            }
            std::string num_str = s.substr(start, i - start);
            try {
                double val = std::stod(num_str);//Это же не читерство? В любом случае, перевод строки в число -
                //не самая сложная задача
                tokens.push_back(Token(TT::Number, val)); 
            }
            catch (...) {
                return std::nullopt;
            }
            continue;//Необязательно, но зачем тратить время на пустые проверки?
        }
        switch (c) {
        case '(': tokens.push_back(Token(TT::Left)); break;
        case ')': tokens.push_back(Token(TT::Right)); break;
        case '+': tokens.push_back(Token(TT::Plus)); break;
        case '-': tokens.push_back(Token(TT::Minus)); break;
        case '*': tokens.push_back(Token(TT::Mult)); break;
        case '/': tokens.push_back(Token(TT::Div)); break;
        default:
            return (std::nullopt);
        }
        i++;
    }

    return (tokens); 
}