#include <gtest/gtest.h>
#include "translator.h"
namespace {
    Token num(double val) { //Это просто для того, чтобы меньше писать потом.
        return Token(TokenType::Number, val);
    }
    Token op(TokenType t) {//Это тоже.
        return Token(t);
    }
}
TEST(ParserTest, MultiplicationHasHigherPriorityThanAddition) {
    std::vector<Token> input = { num(1), op(TokenType::Plus), num(2), op(TokenType::Mult), num(3) };
    //Статический анализ тестируется как бы отдельно от лексического, поэтому вводим не строку, а вектор токенов,
    //как того ожидает функция.
    auto rpn = toRPN(input);
    EXPECT_TRUE(rpn.has_value());
    EXPECT_EQ((*rpn).size(), 5);
    EXPECT_EQ((*rpn)[2].type, TokenType::Number); 
    EXPECT_EQ((*rpn)[3].type, TokenType::Mult);   
    EXPECT_EQ((*rpn)[4].type, TokenType::Plus);
}
TEST(ParserTest, LeftAssociativityForSamePriority) {
    std::vector<Token> input = { num(1), op(TokenType::Minus), num(2), op(TokenType::Plus), num(3) };
    auto rpn = toRPN(input);
    EXPECT_TRUE(rpn.has_value());
    EXPECT_EQ((*rpn)[2].type, TokenType::Minus); 
    EXPECT_EQ((*rpn)[4].type, TokenType::Plus);  
}
TEST(ParserTest, ParenthesesChangePriority) {
    std::vector<Token> input = {
        op(TokenType::Left), num(1), op(TokenType::Plus), num(2), op(TokenType::Right),
        op(TokenType::Mult), num(3)
    };
    auto rpn = toRPN(input);
    EXPECT_TRUE(rpn.has_value());
    EXPECT_EQ((*rpn)[2].type, TokenType::Plus);
    EXPECT_EQ((*rpn)[4].type, TokenType::Mult);
}

TEST(ParserTest, NestedParentheses) {
    std::vector<Token> input = {
        op(TokenType::Left), op(TokenType::Left), num(1), op(TokenType::Plus), num(2), op(TokenType::Right),
        op(TokenType::Mult), num(3), op(TokenType::Right)
    };
    auto rpn = toRPN(input);
    ASSERT_TRUE(rpn.has_value());
    EXPECT_EQ((*rpn)[2].type, TokenType::Plus);
    EXPECT_EQ((*rpn)[4].type, TokenType::Mult);
}
TEST(ParserTest, FailsOnUnbalancedClosingParenthesis) {
    std::vector<Token> input = { num(1), op(TokenType::Plus), num(2), op(TokenType::Right) };
    auto rpn = toRPN(input);
    EXPECT_FALSE(rpn.has_value()); 
}
TEST(ParserTest, FailsOnUnbalancedOpeningParenthesis) {
    std::vector<Token> input = { op(TokenType::Left), num(1), op(TokenType::Plus), num(2) };
    auto rpn = toRPN(input);
    EXPECT_FALSE(rpn.has_value());
}
TEST(ParserTest, EmptyInput) {
    std::vector<Token> input = {};
    auto rpn = toRPN(input);
    ASSERT_TRUE(rpn.has_value());
    EXPECT_TRUE((*rpn).empty());
}
TEST(ParserTest, ComplexExpressionRPN) {
    std::vector<Token> input = {
        num(3), op(TokenType::Plus), num(4), op(TokenType::Mult), num(2),
        op(TokenType::Div), op(TokenType::Left), num(1), op(TokenType::Minus), num(5), op(TokenType::Right)
    };
    auto rpn = toRPN(input);
    ASSERT_TRUE(rpn.has_value());
    ASSERT_EQ(rpn->size(), 9);
    EXPECT_EQ((*rpn)[0].value, 3.0);
    EXPECT_EQ((*rpn)[1].value, 4.0);
    EXPECT_EQ((*rpn)[2].value, 2.0);
    EXPECT_EQ((*rpn)[3].type, TokenType::Mult);
    EXPECT_EQ((*rpn)[4].value, 1.0);
    EXPECT_EQ((*rpn)[5].value, 5.0);
    EXPECT_EQ((*rpn)[6].type, TokenType::Minus);
    EXPECT_EQ((*rpn)[7].type, TokenType::Div);
    EXPECT_EQ((*rpn)[8].type, TokenType::Plus);
}