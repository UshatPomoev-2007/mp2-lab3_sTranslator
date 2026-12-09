#pragma once
#include <string>
#include <vector>
#include <optional>
#include "token.h" 

std::optional<std::vector<Token>> lexer(const std::string& input);

std::optional<std::vector<Token>> toRPN(const std::vector<Token>& tokens);

std::optional<double> evaluate(const std::vector<Token>& rpn);

std::optional<double> evaluateExpression(const std::string& input);