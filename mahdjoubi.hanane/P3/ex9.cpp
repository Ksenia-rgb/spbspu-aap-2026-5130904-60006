// Variant 9:
#include <cstddef>
#include <fstream>
#include <iostream>
#include <limits>
#include <new>
#include <stdexcept>

namespace mahdjoubi
{
  const size_t MAX_FIXED = 10000;

  bool readSize(std::istream & in, size_t & rows, size_t & cols)
  {
    long long r = 0, c = 0;
    if (!(in >> r >> c) || r < 0 || c < 0)
    {
      return false;
    }
    rows = r;
    cols = c;
    if (cols != 0 && rows > std::numeric_limits< size_t >::max() / cols)
    {
      return false;
    }
    return true;
  }

  bool readData(std::istream & in, int * data, size_t size)
  {
    for (size_t i = 0; i < size; ++i)
    {
      if (!(in >> data[i]))
      {
        return false;
      }
    }
    return true;
  }

  bool hasExtraData(std::istream & in)
  {
    char c;
    return static_cast< bool >(in >> c);
  }

  size_t countColsNoSame(const int * m, size_t rows, size_t cols)
  {
    if (rows > 0 && cols > 0 && m == nullptr)
    {
      throw std::invalid_argument("null matrix");
    }
    size_t count = 0;
    for (size_t j = 0; j < cols; ++j)
    {
      bool ok = true;
      for (size_t i = 1; i < rows && ok; ++i)
      {
        if (m[i * cols + j] == m[(i - 1) * cols + j])
        {
          ok = false;
        }
      }
      if (ok)
      {
        ++count;
      }
    }
    return count;
  }
}

int main(int argc, char ** argv)
{
  if (argc != 4)
  {
    std::cerr << "Usage: ./lab num input output\n";
    return 1;
  }
  const char * p = argv[1];
  if (!((p[0] == '1' || p[0] == '2') && p[1] == '\0'))
  {
    std::cerr << "First parameter must be 1 or 2\n";
    return 1;
  }
  int task = p[0] - '0';

  std::ifstream in(argv[2]);
  if (!in)
  {
    std::cerr << "Cannot open input file\n";
    return 2;
  }
  size_t rows = 0, cols = 0;
  if (!mahdjoubi::readSize(in, rows, cols))
  {
    std::cerr << "Invalid matrix\n";
    return 2;
  }
  size_t size = rows * cols;

  int fixed[mahdjoubi::MAX_FIXED] = {};
  int * dynamic = nullptr;
  int * data = fixed;
  int result = 0;

  try
  {
    if (task == 1)
    {
      if (size > mahdjoubi::MAX_FIXED)
      {
        throw std::invalid_argument("matrix too large for fixed array");
      }
    }
    else
    {
      dynamic = new int[size];
      data = dynamic;
    }
    if (!mahdjoubi::readData(in, data, size) || mahdjoubi::hasExtraData(in))
    {
      throw std::invalid_argument("Invalid matrix");
    }
    size_t res = mahdjoubi::countColsNoSame(data, rows, cols);
    std::ofstream out(argv[3]);
    if (!out)
    {
      throw std::runtime_error("Cannot open output file");
    }
    out << res << '\n';
  }
  catch (const std::exception & e)
  {
    std::cerr << e.what() << '\n';
    result = 2;
  }
  delete[] dynamic;
  return result;
}
