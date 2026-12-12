#include <cstddef>
#include <cstring>
#include <fstream>
#include <iostream>
#include <limits>
#include <new>

namespace nurmedov
{
  const std::size_t fixed_capacity = 10000;

  // [NUM-COL-LSR]: 1-based number of the column with the longest run
  // of equal consecutive elements (first such column on ties), 0 if empty
  std::size_t numColLsr(const int* data, std::size_t rows, std::size_t cols)
  {
    if (rows == 0 || cols == 0) {
      return 0;
    }
    std::size_t best_column = 0;
    std::size_t best_length = 0;
    for (std::size_t c = 0; c < cols; ++c) {
      std::size_t current = 1;
      std::size_t longest = 1;
      for (std::size_t r = 1; r < rows; ++r) {
        if (data[r * cols + c] == data[(r - 1) * cols + c]) {
          ++current;
        } else {
          current = 1;
        }
        if (current > longest) {
          longest = current;
        }
      }
      if (longest > best_length) {
        best_length = longest;
        best_column = c + 1;
      }
    }
    return best_column;
  }

  // [LFT-BOT-CNT]: start at bottom-left, go counter-clockwise,
  // add 1, 2, 3, ... to the visited elements
  void addSpiral(int* data, std::size_t rows, std::size_t cols)
  {
    if (rows == 0 || cols == 0) {
      return;
    }
    std::size_t top = 0;
    std::size_t left = 0;
    std::size_t bottom = rows - 1;
    std::size_t right = cols - 1;
    int step = 1;
    while (top <= bottom && left <= right) {
      for (std::size_t c = left; c <= right; ++c) {
        data[bottom * cols + c] += step++;
      }
      for (std::size_t r = bottom; r > top; --r) {
        data[(r - 1) * cols + right] += step++;
      }
      if (top < bottom) {
        for (std::size_t c = right; c > left; --c) {
          data[top * cols + (c - 1)] += step++;
        }
      }
      if (left < right) {
        for (std::size_t r = top + 1; r < bottom; ++r) {
          data[r * cols + left] += step++;
        }
      }
      if (bottom == 0 || right == 0) {
        break;
      }
      ++top;
      ++left;
      --bottom;
      --right;
    }
  }

  bool readMatrix(std::ifstream& input, int* data, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i) {
      if (!(input >> data[i])) {
        return false;
      }
    }
    char extra = 0;
    return !(input >> extra);
  }

  void writeMatrix(std::ofstream& output, const int* data, std::size_t rows, std::size_t cols)
  {
    output << rows << ' ' << cols;
    for (std::size_t i = 0; i < rows * cols; ++i) {
      output << ' ' << data[i];
    }
    output << '\n';
  }

  int process(int* data, std::size_t rows, std::size_t cols, std::ifstream& input, const char* out_name)
  {
    if (!readMatrix(input, data, rows * cols)) {
      std::cerr << "Input file does not contain a correct matrix\n";
      return 2;
    }
    // must be computed BEFORE the matrix is modified
    const std::size_t column = numColLsr(data, rows, cols);
    addSpiral(data, rows, cols);

    std::ofstream output(out_name);
    if (!output) {
      std::cerr << "Cannot open output file\n";
      return 2;
    }
    writeMatrix(output, data, rows, cols);
    output << column << '\n';
    return 0;
  }

  int run(bool fixed, const char* in_name, const char* out_name)
  {
    std::ifstream input(in_name);
    if (!input) {
      std::cerr << "Cannot open input file\n";
      return 2;
    }
    int rows = 0;
    int cols = 0;
    if (!(input >> rows >> cols) || rows < 0 || cols < 0) {
      std::cerr << "Input file does not contain a correct matrix\n";
      return 2;
    }
    const std::size_t r = static_cast< std::size_t >(rows);
    const std::size_t c = static_cast< std::size_t >(cols);
    if (r != 0 && c > std::numeric_limits< std::size_t >::max() / r) {
      std::cerr << "Matrix is too large\n";
      return 2;
    }
    const std::size_t count = r * c;

    if (fixed) {
      if (count > fixed_capacity) {
        std::cerr << "Matrix is too large for a fixed array\n";
        return 2;
      }
      int data[fixed_capacity] = {};
      return process(data, r, c, input, out_name);
    }

    int* data = nullptr;
    try {
      data = new int[count];
    } catch (const std::bad_alloc&) {
      std::cerr << "Not enough memory\n";
      return 2;
    }
    const int code = process(data, r, c, input, out_name);
    delete[] data;
    return code;
  }
}

int main(int argc, char* argv[])
{
  if (argc != 4) {
    std::cerr << "Usage: ./lab num input output\n";
    return 1;
  }
  if (std::strcmp(argv[1], "1") != 0 && std::strcmp(argv[1], "2") != 0) {
    std::cerr << "First parameter must be 1 or 2\n";
    return 1;
  }
  return nurmedov::run(std::strcmp(argv[1], "1") == 0, argv[2], argv[3]);
}
