
#include "RPN.hpp"

#include <stack>
#include <iostream>
#include <stdexcept>

namespace
{
  void performOperation(const char op, std::stack<double>& nums)
  {
    if (nums.size() < 2) throw(std::runtime_error("missing number"));

    double second =  nums.top();
    nums.pop();
    double first =  nums.top();
    nums.pop();

    switch (op)
    {
      case '+':
        nums.push(first + second);
        break;
      case '-':
        nums.push(first - second);
        break;
      case '*':
        nums.push(first * second);
        break;
      case '/':
        if (second == 0) throw(std::runtime_error("division by zero"));
        nums.push(first / second);
        break;
    }
  }
}

double calculate(const std::string& input)
{
  std::stack<double> nums;
  std::size_t i = 0;

  i = input.find_first_not_of(" \f\n\r\t\v", i);

  for (;i < input.size();)
  {
    const char c = input[i];

    if (std::isdigit(static_cast<unsigned char>(c))) nums.push(c - '0');
    else if (c == '+' || c == '-' || c == '*' || c == '/') performOperation(c, nums);
    else throw(std::runtime_error("invalid token"));

    if (++i == input.size()) break;

    if (!std::isspace(static_cast<unsigned char>(input[i]))) throw(std::runtime_error("missing space"));

    i = input.find_first_not_of(" \f\n\r\t\v", i);
  }

  if (nums.size() < 1) throw(std::runtime_error("missing number"));
  if (nums.size() > 1) throw(std::runtime_error("missing operator"));
  return nums.top();
}