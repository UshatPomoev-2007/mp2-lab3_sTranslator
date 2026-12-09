#include "translator.h"

std::optional<double> evaluateExpression(const std::string& input) {
    auto tokens = lexer(input);//std::optional явно можно назвать тем, по чему auto плачет.
    if (!tokens) {
        return std::nullopt; 
    }
    auto rpn = toRPN(*tokens);
    if (!rpn) {
        return std::nullopt; // Ошибка синтаксиса (скобки, порядок операторов)
    }
    return evaluate(*rpn); // Вернёт либо число, либо nullopt (деление на ноль)
}