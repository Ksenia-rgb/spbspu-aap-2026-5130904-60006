#include <iostream>
#include <cstddef>

namespace chizhova
{
  int run()
  {
    constexpr int kErrorCode = 1;
    constexpr int kSuccessCode = 0;
    std::size_t maxLength = 0;
    std::size_t currentLength = 0;
    bool isFirst = true;
    int previousValue = 0;
    std::size_t countGreaterLess = 0;
    
    int firstValue = 0;
    int secondValue = 0;
    int thirdValue = 0;
    int state = 0;
    int currentValue = 0;
    
    while (std::cin >> currentValue)
    {
      if (currentValue == 0)
      {
        break;
      }
      
      if (isFirst)
      {
        previousValue = currentValue;
        currentLength = 1;
        maxLength = 1;
        isFirst = false;
      }
      else
      {
        if (currentValue >= previousValue)
        {
          ++currentLength;
        }
        else
        {
          currentLength = 1;
        }
        
        if (currentLength > maxLength)
        {
          maxLength = currentLength;
        }
        previousValue = currentValue;
      }
      
      if (state == 0)
      {
        firstValue = currentValue;
        state = 1;
      }
      else if (state == 1)
      {
        secondValue = currentValue;
        state = 2;
      }
      else
      {
        thirdValue = currentValue;
        if (firstValue > secondValue && secondValue > thirdValue)
        {
          ++countGreaterLess;
        }
        firstValue = secondValue;
        secondValue = thirdValue;
      }
    }
    
    if (std::cin.fail())
    {
      std::cerr << "Unexpected input\n";
      return kErrorCode;
    }
    
    std::cout << maxLength << "\n";
    std::cout << countGreaterLess << "\n";
    return kSuccessCode;
  }
}
int main()
{
  return chizhova::run();
}
