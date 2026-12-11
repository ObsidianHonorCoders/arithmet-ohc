#include <gtest/gtest.h>

#include <stdexcept>

#include "aritmetic_bot_calileus/bot_header.hpp"

TEST(CalileusArithmeticBot, EvaluatesBasicOperations)
{
    EXPECT_DOUBLE_EQ(calileus_aritmetic_bot::calculate("2 + 2"), 4.0);
    EXPECT_DOUBLE_EQ(calileus_aritmetic_bot::calculate("10 - 3"), 7.0);
    EXPECT_DOUBLE_EQ(calileus_aritmetic_bot::calculate("3 * 4"), 12.0);
    EXPECT_DOUBLE_EQ(calileus_aritmetic_bot::calculate("10 / 2"), 5.0);
}

TEST(CalileusArithmeticBot, HonorsPrecedenceAndAssociativity)
{
    EXPECT_DOUBLE_EQ(calileus_aritmetic_bot::calculate("2 + 3 * 4"), 14.0);
    EXPECT_DOUBLE_EQ(calileus_aritmetic_bot::calculate("10 - 3 + 2"), 9.0);
    EXPECT_DOUBLE_EQ(calileus_aritmetic_bot::calculate("24 / 4 / 2"), 3.0);
}

TEST(CalileusArithmeticBot, SupportsParenthesesUnarySignsAndDecimals)
{
    EXPECT_DOUBLE_EQ(calileus_aritmetic_bot::calculate("(2 + 3) * 4"), 20.0);
    EXPECT_DOUBLE_EQ(calileus_aritmetic_bot::calculate("-(1.5 + .5)"), -2.0);
    EXPECT_DOUBLE_EQ(calileus_aritmetic_bot::calculate("1e2 + 2"), 102.0);
}

TEST(CalileusArithmeticBot, RejectsMalformedExpressions)
{
    EXPECT_THROW(calileus_aritmetic_bot::calculate(""), std::invalid_argument);
    EXPECT_THROW(calileus_aritmetic_bot::calculate("2 +"), std::invalid_argument);
    EXPECT_THROW(calileus_aritmetic_bot::calculate("(2 + 3"), std::invalid_argument);
    EXPECT_THROW(calileus_aritmetic_bot::calculate("2 3"), std::invalid_argument);
}

TEST(CalileusArithmeticBot, RejectsDivisionByZero)
{
    EXPECT_THROW(calileus_aritmetic_bot::calculate("1 / 0"), std::domain_error);
}
