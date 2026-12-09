#include "translator.h"
#include "stack.h"

std::optional<double> evaluate(const std::vector<Token>& rpn) {
    Stack<double> values;
    for (int i = 0;i<rpn.size();i++) {
        Token tok = rpn[i];
        if (tok.type == TokenType::Number) {
            values.push(tok.value);
            continue;
        }
        if (is_operator(tok)) {
            if (values.len() < 2) {
                return std::nullopt;
            }
            double b = values.top();
            values.pop();
            double a = values.top();
            values.pop();
            double res = 0.0;
            switch (tok.type) {
            case TokenType::Plus:
                res = a + b;
                break;
            case TokenType::Minus:
                res = a - b;
                break;
            case TokenType::Mult:
                res = a * b;
                break;
            case TokenType::Div:
                if (b == 0.0) {
                    return std::nullopt;
                }
                res = a / b;
                break;
            default:
                return(std::nullopt); 
            }
            values.push(res);
        }
    }
    if (values.len() != 1) {
        return (std::nullopt);
    }

    return (values.top());
}