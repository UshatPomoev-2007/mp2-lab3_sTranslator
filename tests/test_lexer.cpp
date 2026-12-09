#include <gtest/gtest.h>
#include "translator.h" 
TEST(LexerTest, HandlesSingleNumber) {
    std::string input = "42";
    auto tokens = lexer(input);
    EXPECT_TRUE(tokens.has_value());
    EXPECT_EQ(tokens->size(), 1);
    EXPECT_EQ((*tokens)[0].type, TokenType::Number);
    EXPECT_DOUBLE_EQ((*tokens)[0].value, 42.0);
}
TEST(LexerTest, HandlesOperatorsAndNumbers) {
    auto tokens = lexer("1+2");
    EXPECT_TRUE(tokens.has_value());
    EXPECT_EQ(tokens->size(), 3);
    EXPECT_EQ((*tokens)[0].type, TokenType::Number);
    EXPECT_EQ((*tokens)[1].type, TokenType::Plus);
    EXPECT_EQ((*tokens)[2].type, TokenType::Number);
}
TEST(LexerTest, IgnoresWhitespace) {
    auto tokens = lexer("  1   +   2.5  ");
    EXPECT_TRUE(tokens.has_value());
    EXPECT_EQ((*tokens).size(), 3);
    EXPECT_DOUBLE_EQ((*tokens)[2].value, 2.5);
}
TEST(LexerTest, HandlesEmptyString) {
    auto tokens = lexer("");
    EXPECT_TRUE(tokens.has_value());
    EXPECT_TRUE(tokens->empty());    
}
TEST(LexerTest, FailsOnInvalidCharacter) {
    auto tokens = lexer("1 + a");
    EXPECT_FALSE(tokens.has_value());
}
TEST(LexerTest, FailsOnDoubleDot) {
    auto tokens = lexer("1.2.3");
    EXPECT_FALSE(tokens.has_value());
}
TEST(LexerTest, FailsOnSingleDot) {
    auto tokens = lexer(".");
    EXPECT_FALSE(tokens.has_value());
}