#include "translator.h"
#include "stack.h"
#include <vector>

std::optional<std::vector<Token>> toRPN(const std::vector<Token>& tokens) {
    std::vector<Token> output;
    Stack<Token> op_stack;
    for (int i = 0; i < tokens.size(); i++) {
        Token tok = tokens[i];
        if (tok.type == TokenType::Number) {
            output.push_back(tok);
            continue; 
        }
        if (tok.type == TokenType::Left) {
            op_stack.push(tok);
            continue;
        }
        if (tok.type == TokenType::Right) {
            while (!op_stack.empty() && op_stack.top().type != TokenType::Left) {
                output.push_back(op_stack.top());
                op_stack.pop();
            }
            if (op_stack.empty()) {
                return(std::nullopt);
            }
            op_stack.pop();
            continue;
        }
        if (is_operator(tok)) {
            while (!op_stack.empty() &&
                is_operator(op_stack.top()) &&
                priority(op_stack.top()) >= priority(tok)) {
                output.push_back(op_stack.top());
                op_stack.pop();
            }
            op_stack.push(tok);
            continue;
        }
    }
    while (!op_stack.empty()) {
        if (op_stack.top().type == TokenType::Left || op_stack.top().type == TokenType::Right) {
            return(std::nullopt);
        }

        output.push_back(op_stack.top());
        op_stack.pop();
    }

    return(output);
}