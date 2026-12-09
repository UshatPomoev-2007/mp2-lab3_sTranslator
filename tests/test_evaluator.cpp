#include <gtest/gtest.h>
#include "translator.h"
Token num(double val) { 
	return Token(TokenType::Number, val); 
}
Token op(TokenType t) { 
	return Token(t); 
}
TEST(EvaluatorTest, HandlesAddition) {
    std::vector<Token> rpn = { num(2), num(3), op(TokenType::Plus) };
    auto result = evaluate(rpn);
    EXPECT_TRUE(result.has_value());
    EXPECT_DOUBLE_EQ(*result, 5.0);
}
TEST(EvaluatorTest, HandlesSubtraction) {
    std::vector<Token> rpn = { num(10), num(4), op(TokenType::Minus) };
    auto result = evaluate(rpn);
    EXPECT_TRUE(result.has_value());
    EXPECT_DOUBLE_EQ(*result, 6.0);
}
TEST(EvaluatorTest, HandlesMultiplicationAndDivision) {
    std::vector<Token> rpn_mul = { num(3), num(4), op(TokenType::Mult) };
    EXPECT_DOUBLE_EQ(*evaluate(rpn_mul), 12.0);
    std::vector<Token> rpn_div = { num(15), num(3), op(TokenType::Div) };
    EXPECT_DOUBLE_EQ(*evaluate(rpn_div), 5.0);
}
TEST(EvaluatorTest, RespectsOperandOrderForSubtraction) {
    std::vector<Token> rpn = { num(10), num(2), op(TokenType::Minus) };
    auto result = evaluate(rpn);
    EXPECT_TRUE(result.has_value());
    EXPECT_DOUBLE_EQ(*result, 8.0);
}

TEST(EvaluatorTest, RespectsOperandOrderForDivision) {
    std::vector<Token> rpn = { num(10), num(2), op(TokenType::Div) };
    auto result = evaluate(rpn);
    EXPECT_TRUE(result.has_value());
    EXPECT_DOUBLE_EQ(*result, 5.0);
}
TEST(EvaluatorTest, HandlesComplexExpression) {
    std::vector<Token> rpn = {
        num(1), num(2), op(TokenType::Plus),
        num(3), op(TokenType::Mult)
    };
    auto result = evaluate(rpn);
    EXPECT_TRUE(result.has_value());
    EXPECT_DOUBLE_EQ(*result, 9.0);
}
TEST(EvaluatorTest, FailsOnDivisionByZero) {
    std::vector<Token> rpn = { num(5), num(0), op(TokenType::Div) };
    auto result = evaluate(rpn);
    EXPECT_FALSE(result.has_value()); 
}
TEST(EvaluatorTest, FailsOnNotEnoughOperands) {
    std::vector<Token> rpn = { num(5), op(TokenType::Plus) };
    auto result = evaluate(rpn);
    EXPECT_FALSE(result.has_value());
}
TEST(EvaluatorTest, FailsOnTooManyNumbers) {
    std::vector<Token> rpn = { num(5), num(10) };
    auto result = evaluate(rpn);
    EXPECT_FALSE(result.has_value());
}
TEST(EvaluatorTest, EmptyRPNReturnsNullopt) {
    std::vector<Token> rpn = {};
    auto result = evaluate(rpn);
    EXPECT_FALSE(result.has_value());
}
TEST(EvaluatorTest, HandlesFloatingPointNumbers) {
    std::vector<Token> rpn = { num(1.5), num(2.5), op(TokenType::Plus) };
    auto result = evaluate(rpn);
    EXPECT_TRUE(result.has_value());
    EXPECT_DOUBLE_EQ(*result, 4.0);
}