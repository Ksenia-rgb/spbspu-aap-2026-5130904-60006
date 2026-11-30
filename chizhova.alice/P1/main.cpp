#include <iostream>
#include <cstddef>

namespace chizhova
{
  int run()
  {
    constexpr int kErrorCode = 1;
    constexpr int kSuccessCode = 0;

    std::size_t max_length = 0;
    std::size_t current_length = 0;
    bool is_first = true;
    int previous_value = 0;
    std::size_t count_greater_less = 0;
    
    int first_value = 0;
    int second_value = 0;
    int third_value = 0;
    int state = 0;
    int current_value = 0;

    while (std::cin >> current_value)
    {
      if (current_value == 0)
      {
        break;
      }

      if (is_first)
      {
        previous_value = current_value;
        current_length = 1;
        max_length = 1;
        is_first = false;
      }
      else
      {
        if (current_value >= previous_value)
        {
          ++current_length;
        }
        else
        {
          current_length = 1;
        }

        if (current_length > max_length)
        {
          max_length = current_length;
        }
        previous_value = current_value;
      }

      if (state == 0)
      {
        first_value = current_value;
        state = 1;
      }
      else if (state == 1)
      {
        second_value = current_value;
        state = 2;
      }
      else
      {
        third_value = current_value;
        if (first_value > second_value && second_value > third_value)
        {
          ++count_greater_less;
        }
        first_value = second_value;
        second_value = third_value;
      }
    }

    if (std::cin.fail())
    {
      std::cerr << "Unexpected input\n";
      return kErrorCode;
    }

    std::cout << max_length << "\n";
    std::cout << count_greater_less << "\n";
    return kSuccessCode;
  }
}

int main()
{
  return chizhova::run();
}