#include <iostream>
#include <fstream>
#include <string>
#include <cstddef>

namespace braterskaia
{
  const int ERR_INPUT = 1;
  const int ERR_MATRIX = 2;
  const int ARGS_COUNT = 4;
  const int MODE_SPIRAL = 1;
  const int MODE_DYNAMIC = 2;
  const std::size_t MAX_ELEMENTS = 10000;

  bool checkArguments(const int argc, char* argv[])
  {
    if (argc != ARGS_COUNT)
    {
      std::cerr << "Error: wrong number of arguments\n";
      return false;
    }

    const std::string mode = argv[1];
    if (mode != "1" && mode != "2")
    {
      std::cerr << "Error: mode must be 1 or 2\n";
      return false;
    }

    return true;
  }

  bool readMatrix(std::istream& in, int* matrix, const std::size_t rows, const std::size_t cols)
  {
    for (std::size_t i = 0; i < rows; ++i)
    {
      for (std::size_t j = 0; j < cols; ++j)
      {
        if (!(in >> matrix[i * cols + j]))
        {
          return false;
        }
      }
    }
    return true;
  }

  bool hasExtraInput(std::istream& in)
  {
    int extra = 0;
    return static_cast< bool >(in >> extra);
  }

  void transformSpiral(int* matrix, const std::size_t rows, const std::size_t cols)
  {
    std::size_t top = 0;
    std::size_t bottom = rows - 1;
    std::size_t left = 0;
    std::size_t right = cols - 1;
    int counter = 1;

    while (top <= bottom && left <= right)
    {
      for (std::size_t i = top; i <= bottom; ++i)
      {
        matrix[i * cols + left] += counter++;
      }
      ++left;

      if (left > right)
      {
        break;
      }

      for (std::size_t i = left; i <= right; ++i)
      {
        matrix[bottom * cols + i] += counter++;
      }
      if (bottom == 0)
      {
        break;
      }
      --bottom;

      if (top <= bottom)
      {
        for (std::size_t i = bottom + 1; i-- > top;)
        {
          matrix[i * cols + right] += counter++;
        }
        if (right == 0)
        {
          break;
        }
        --right;
      }

      if (left <= right)
      {
        for (std::size_t i = right + 1; i-- > left;)
        {
          matrix[top * cols + i] += counter++;
        }
        ++top;
      }
    }
  }

  int countDiagonals(const int* matrix, const std::size_t rows, const std::size_t cols)
  {
    int count = 0;
    const long long startOffset = -static_cast< long long >(rows) + 1;
    const long long endOffset = static_cast< long long >(cols);

    for (long long offset = startOffset; offset < endOffset; ++offset)
    {
      if (offset == 0)
      {
        continue;
      }

      bool hasZero = false;
      bool hasElements = false;

      for (std::size_t i = 0; i < rows; ++i)
      {
        const long long j = static_cast< long long >(i) + offset;
        if (j >= 0 && j < static_cast< long long >(cols))
        {
          hasElements = true;
          if (matrix[i * cols + static_cast< std::size_t >(j)] == 0)
          {
            hasZero = true;
            break;
          }
        }
      }

      if (hasElements && !hasZero)
      {
        ++count;
      }
    }
    return count;
  }

  void processMatrix(int* matrix, const std::size_t rows, const std::size_t cols, std::ostream& out)
  {
    transformSpiral(matrix, rows, cols);
    const int result = countDiagonals(matrix, rows, cols);
    out << result << '\n';
  }

  int readDimensions(std::istream& in, std::size_t& rows, std::size_t& cols)
  {
    if (!(in >> rows >> cols))
    {
      std::cerr << "Error: cannot read matrix dimensions\n";
      return ERR_MATRIX;
    }
    return 0;
  }
}

int main(int argc, char* argv[])
{
  using namespace braterskaia;

  if (!checkArguments(argc, argv))
  {
    return ERR_INPUT;
  }

  std::ifstream inFile(argv[2]);
  if (!inFile)
  {
    std::cerr << "Error: cannot open input file\n";
    return ERR_INPUT;
  }

  std::ofstream outFile(argv[3]);
  if (!outFile)
  {
    std::cerr << "Error: cannot open output file\n";
    return ERR_INPUT;
  }

  std::size_t rows = 0;
  std::size_t cols = 0;

  const int readResult = readDimensions(inFile, rows, cols);
  if (readResult != 0)
  {
    return readResult;
  }

  if (rows == 0 || cols == 0)
  {
    outFile << 0 << '\n';
    return 0;
  }

  if (rows > MAX_ELEMENTS / cols)
  {
    std::cerr << "Error: matrix is too large\n";
    return ERR_MATRIX;
  }

  const std::size_t totalElements = rows * cols;
  const int mode = std::stoi(argv[1]);

  if (mode == MODE_SPIRAL)
  {
    int matrix[MAX_ELEMENTS];

    if (!readMatrix(inFile, matrix, rows, cols))
    {
      std::cerr << "Error: invalid matrix data\n";
      return ERR_MATRIX;
    }

    if (hasExtraInput(inFile))
    {
      std::cerr << "Error: extra values after matrix\n";
      return ERR_MATRIX;
    }

    processMatrix(matrix, rows, cols, outFile);
  }
  else if (mode == MODE_DYNAMIC)
  {
    int* const matrix = new int[totalElements];

    if (!readMatrix(inFile, matrix, rows, cols))
    {
      delete[] matrix;
      std::cerr << "Error: invalid matrix data\n";
      return ERR_MATRIX;
    }

    if (hasExtraInput(inFile))
    {
      delete[] matrix;
      std::cerr << "Error: extra values after matrix\n";
      return ERR_MATRIX;
    }

    processMatrix(matrix, rows, cols, outFile);

    delete[] matrix;
  }

  return 0;
}
