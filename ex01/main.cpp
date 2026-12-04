
#include <iostream>

#include "RPN.hpp"

int main(int argc, char** argv)
{
  if (argc != 2)
  {
    std::cerr << "ERROR: please provide exactly one argument\n";
    return 1;
  }

  try
  {
    std::cout << calculate(argv[1]) << '\n';
  }
  catch (const std::exception& e)
  {
    std::cerr << "ERROR: " << e.what() << '\n';
    return 1;
  }

  return (0);
}