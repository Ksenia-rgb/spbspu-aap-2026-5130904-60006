#include <iostream>
#include <cstddef>
#include <limits>

namespace chizhova
{
  int run()
  {
    constexpr int k_error_code = 1;
    constexpr int k_success_code = 0;
    std::size_t rows = 0;
    std::size_t cols = 0;

    if (!(std::cin >> rows >> cols))
    {
      std::cerr << "Unexpected input\n";
      return k_error_code;
    }

    if (rows == 0 || cols == 0)
    {
      std::cout << 0 << "\n";
      std::cout << 0 << "\n";
      return k_success_code;
    }

    int *const matrix = new int[rows * cols];

    for (std::size_t i = 0; i < rows; ++i)
    {
      for (std::size_t j = 0; j < cols; ++j)
      {
        if (!(std::cin >> matrix[i * cols + j]))
        {
          std::cerr << "Unexpected input\n";
          delete[] matrix;
          return k_error_code;
        }
      }
    }

    int min_diag_sum = std::numeric_limits<int>::max();
    bool found_diagonal = false;
    const std::ptrdiff_t start_d = -(static_cast<std::ptrdiff_t>(rows) - 1);
    const std::ptrdiff_t end_d = static_cast<std::ptrdiff_t>(cols);

    for (std::ptrdiff_t d = start_d; d < end_d; ++d)
    {
      if (d == 0)
      {
        continue;
      }

      int current_sum = 0;
      bool has_elements = false;

      for (std::size_t i = 0; i < rows; ++i)
      {
        const std::ptrdiff_t j = static_cast<std::ptrdiff_t>(i) + d;

        if (j >= 0 && j < static_cast<std::ptrdiff_t>(cols))
        {
          current_sum += matrix[i * cols + static_cast<std::size_t>(j)];
          has_elements = true;
        }
      }

      if (has_elements && (!found_diagonal || current_sum < min_diag_sum))
      {
        min_diag_sum = current_sum;
        found_diagonal = true;
      }
    }

    std::size_t valid_cols_count = 0;

    for (std::size_t j = 0; j < cols; ++j)
    {
      bool has_adjacent_duplicates = false;

      for (std::size_t i = 1; i < rows; ++i)
      {
        if (matrix[i * cols + j] == matrix[(i - 1) * cols + j])
        {
          has_adjacent_duplicates = true;
          break;
        }
      }

      if (!has_adjacent_duplicates)
      {
        ++valid_cols_count;
      }
    }

    delete[] matrix;

    std::cout << min_diag_sum << "\n";
    std::cout << valid_cols_count << "\n";

    return k_success_code;
  }
}

int main()
{
  return chizhova::run();
}
