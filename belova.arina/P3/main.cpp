#include <cstddef>
#include <fstream>
#include <iostream>

namespace belova {
  constexpr std::size_t max_elements = 10000;

  void transformSpiral(int *matrix, std::size_t rows, std::size_t cols)
  {
    std::size_t top = 0;
    std::size_t bottom = rows - 1;
    std::size_t left = 0;
    std::size_t right = cols - 1;
    int decrement = 1;

    while (top <= bottom && left <= right) {
      for (std::size_t j = left; j <= right; ++j) {
        matrix[top * cols + j] -= decrement++;
      }
      ++top;

      for (std::size_t i = top; i <= bottom; ++i) {
        matrix[i * cols + right] -= decrement++;
      }

      if (right == 0) {
        break;
      }
      --right;

      if (top <= bottom) {
        for (std::size_t j = right + 1; j-- > left;) {
          matrix[bottom * cols + j] -= decrement++;
        }
        --bottom;
      }

      if (left <= right) {
        for (std::size_t i = bottom + 1; i-- > top;) {
          matrix[i * cols + left] -= decrement++;
        }
        ++left;
      }
    }
  }

  bool run(std::istream &input, std::ostream &output, int mode)
  {
    std::size_t rows = 0;
    std::size_t cols = 0;

    if (!(input >> rows >> cols)) {
      return false;
    }

    if (rows == 0 && cols == 0) {
      output << 0 << '\n';
      output << "0 0\n";
      return output.good();
    }

    if (rows == 0 || cols == 0 || rows > max_elements || cols > max_elements) {
      return false;
    }

    if (rows > max_elements / cols) {
      return false;
    }

    const std::size_t total = rows * cols;
    int stack_matrix[max_elements] = {};
    int *matrix = stack_matrix;

    if (mode == 2) {
      matrix = new int[total];
    }

    for (std::size_t i = 0; i < total; ++i) {
      if (!(input >> matrix[i])) {
        if (mode == 2) {
          delete[] matrix;
        }
        return false;
      }
    }

    std::size_t count = 0;

    for (std::size_t i = 0; i < rows; ++i) {
      for (std::size_t j = 0; j < cols; ++j) {
        const int value = matrix[i * cols + j];
        bool min_in_row = true;
        bool max_in_col = true;

        for (std::size_t k = 0; k < cols; ++k) {
          if (matrix[i * cols + k] < value) {
            min_in_row = false;
            break;
          }
        }

        for (std::size_t k = 0; k < rows; ++k) {
          if (matrix[k * cols + j] > value) {
            max_in_col = false;
            break;
          }
        }

        if (min_in_row && max_in_col) {
          ++count;
        }
      }
    }

    output << count << '\n';

    transformSpiral(matrix, rows, cols);

    output << rows << ' ' << cols << '\n';

    for (std::size_t i = 0; i < total; ++i) {
      output << matrix[i];

      if ((i + 1) % cols == 0) {
        output << '\n';
      } else {
        output << ' ';
      }
    }

    if (mode == 2) {
      delete[] matrix;
    }

    return output.good();
  }
}

int main(int argc, char **argv)
{
  if (argc != 4) {
    std::cerr << "incorrect number of arguments\n";
    return 1;
  }

  if (argv[1][0] != '1' && argv[1][0] != '2') {
    std::cerr << "incorrect mode\n";
    return 1;
  }

  if (argv[1][1] != '\0') {
    std::cerr << "incorrect mode\n";
    return 1;
  }

  std::ifstream input(argv[2]);
  if (!input) {
    std::cerr << "cannot open input file\n";
    return 2;
  }

  std::ofstream output(argv[3]);
  if (!output) {
    std::cerr << "cannot open output file\n";
    return 2;
  }

  const int mode = argv[1][0] - '0';

  if (!belova::run(input, output, mode)) {
    std::cerr << "incorrect input data\n";
    return 2;
  }

  return 0;
}
