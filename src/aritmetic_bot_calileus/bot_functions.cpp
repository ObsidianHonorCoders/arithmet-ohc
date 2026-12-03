/// @file      bot_functions.cpp
/// @brief     Implementation file for Calileus's arithmetic bot.
/// @author    Calileus
/// @date      2026-03-10
/// @copyright 2026 Obsidian Honor Coders. Licensed under Apache 2.0.
/// @see       https://github.com/ObsidianHonorCoders/arithmet-ohc
/// @details   Contains the implementation of Calileus's arithmetic calculation functions.

#include "aritmetic_bot_calileus/bot_header.hpp"

#include <cerrno>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <stdexcept>
#include <string_view>

namespace
{
class ExpressionParser
{
public:
  explicit ExpressionParser(std::string_view expression)
    : Expression(expression)
  {
  }

  double Parse()
  {
    const double result = ParseExpression();
    SkipWhitespace();
    if (Position != Expression.size())
    {
      throw std::invalid_argument("Unexpected token in expression");
    }
    return result;
  }

private:
  double ParseExpression()
  {
    double result = ParseTerm();
    while (true)
    {
      if (Match('+'))
      {
        result += ParseTerm();
      }
      else if (Match('-'))
      {
        result -= ParseTerm();
      }
      else
      {
        return result;
      }
    }
  }

  double ParseTerm()
  {
    double result = ParseUnary();
    while (true)
    {
      if (Match('*'))
      {
        result *= ParseUnary();
      }
      else if (Match('/'))
      {
        const double divisor = ParseUnary();
        if (divisor == 0.0)
        {
          throw std::domain_error("Division by zero");
        }
        result /= divisor;
      }
      else
      {
        return result;
      }
    }
  }

  double ParseUnary()
  {
    if (Match('+'))
    {
      return ParseUnary();
    }
    if (Match('-'))
    {
      return -ParseUnary();
    }
    return ParsePrimary();
  }

  double ParsePrimary()
  {
    if (Match('('))
    {
      const double result = ParseExpression();
      if (!Match(')'))
      {
        throw std::invalid_argument("Missing closing parenthesis");
      }
      return result;
    }
    return ParseNumber();
  }

  double ParseNumber()
  {
    SkipWhitespace();
    const std::size_t start = Position;
    bool hasDigits = false;
    while (Position < Expression.size() && std::isdigit(static_cast<unsigned char>(Expression[Position])))
    {
      hasDigits = true;
      ++Position;
    }
    if (Position < Expression.size() && Expression[Position] == '.')
    {
      ++Position;
      while (Position < Expression.size() && std::isdigit(static_cast<unsigned char>(Expression[Position])))
      {
        hasDigits = true;
        ++Position;
      }
    }
    if (!hasDigits)
    {
      throw std::invalid_argument("Expected a number");
    }
    if (Position < Expression.size() && (Expression[Position] == 'e' || Expression[Position] == 'E'))
    {
      ++Position;
      if (Position < Expression.size() && (Expression[Position] == '+' || Expression[Position] == '-'))
      {
        ++Position;
      }
      const std::size_t exponentStart = Position;
      while (Position < Expression.size() && std::isdigit(static_cast<unsigned char>(Expression[Position])))
      {
        ++Position;
      }
      if (Position == exponentStart)
      {
        throw std::invalid_argument("Expected exponent digits");
      }
    }

    const std::string literal(Expression.substr(start, Position - start));
    char* end = nullptr;
    errno = 0;
    const double value = std::strtod(literal.c_str(), &end);
    if (errno == ERANGE || end != literal.c_str() + literal.size() || !std::isfinite(value))
    {
      throw std::invalid_argument("Numeric literal is out of range");
    }
    return value;
  }

  bool Match(char expected)
  {
    SkipWhitespace();
    if (Position < Expression.size() && Expression[Position] == expected)
    {
      ++Position;
      return true;
    }
    return false;
  }

  void SkipWhitespace()
  {
    while (Position < Expression.size() && std::isspace(static_cast<unsigned char>(Expression[Position])))
    {
      ++Position;
    }
  }

  std::string_view Expression;
  std::size_t Position = 0;
};
}

/// @brief  Calculates the result of a mathematical expression.
/// @param  expression String containing the mathematical expression to evaluate.
/// @return Double value representing the result of the calculation.
/// @throws std::invalid_argument when the expression is malformed.
/// @throws std::domain_error when the expression divides by zero.
double calileus_aritmetic_bot::calculate(std::string expression)
{
  return ExpressionParser(expression).Parse();
}
