#include <gtest/gtest.h>
#include "translator.h"
TEST(TranslatorTest, EvaluatesSimpleExpression) {
    auto result = evaluateExpression("1+5.4");
    EXPECT_TRUE(result.has_value());
    EXPECT_DOUBLE_EQ(*result, 6.4);
}
TEST(TranslatorTest, HandlesWhitespaces) {
    auto result = evaluateExpression("  10  -  4  ");
    EXPECT_TRUE(result.has_value());
    EXPECT_DOUBLE_EQ(*result, 6.0);
}
TEST(TranslatorTest, RespectsOperatorPriority) {
    auto result = evaluateExpression("2+3*4");
    EXPECT_TRUE(result.has_value());
    EXPECT_DOUBLE_EQ(*result, 14.0);
}
TEST(TranslatorTest, HandlesParentheses) {
    auto result = evaluateExpression("(2+3)*4");
    EXPECT_TRUE(result.has_value());
    EXPECT_DOUBLE_EQ(*result, 20.0);
}
TEST(TranslatorTest, HandlesNestedParentheses) {
    auto result = evaluateExpression("((2+3)*(4-1))");
    EXPECT_TRUE(result.has_value());
    EXPECT_DOUBLE_EQ(*result, 15.0);
}
TEST(TranslatorTest, FailsOnInvalidCharacters) {
    EXPECT_FALSE(evaluateExpression("klh").has_value());
    EXPECT_FALSE(evaluateExpression("1+2@").has_value());
    EXPECT_FALSE(evaluateExpression("1.2.3").has_value());
}
TEST(TranslatorTest, FailsOnUnbalancedParentheses) {
    EXPECT_FALSE(evaluateExpression("1+2)").has_value());
    EXPECT_FALSE(evaluateExpression("(1+2").has_value());
    EXPECT_FALSE(evaluateExpression(")7-").has_value());
}
TEST(TranslatorTest, FailsOnDivisionByZero) {
    EXPECT_FALSE(evaluateExpression("1/0").has_value());
    EXPECT_FALSE(evaluateExpression("5/(3-3)").has_value());
}
TEST(TranslatorTest, HandlesEmptyInput) {
    EXPECT_FALSE(evaluateExpression("").has_value());
    EXPECT_FALSE(evaluateExpression("   ").has_value());
}
TEST(TranslatorTest, HandlesLongExpression) {
    std::string long_expr = "1";
    for (int i = 0; i < 99; ++i) {
        long_expr += "+1";
    }
    auto result = evaluateExpression(long_expr);
    EXPECT_TRUE(result.has_value());
    EXPECT_DOUBLE_EQ(*result, 100.0);
}