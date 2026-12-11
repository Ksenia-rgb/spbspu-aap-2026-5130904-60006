#include <iostream>
#include <fstream>
#include <cstddef>
#include <limits>
#include <cstring>

namespace chizhova
{
  int run(int argc, char **argv)
  {
    if (argc != 4 || (std::strcmp(argv[1], "1") != 0 && std::strcmp(argv[1], "2") != 0))
    {
      std::cerr << "Invalid arguments\n";
      return 1;
    }
    std::ifstream in(argv[2]);
    std::ofstream out(argv[3]);
    if (!in || !out)
    {
      std::cerr << "File error\n";
      return 1;
    }
    std::size_t rows = 0;
    std::size_t cols = 0;
    if (!(in >> rows >> cols))
    {
      std::cerr << "Input error\n";
      return 1;
    }
    if (rows == 0 || cols == 0)
    {
      out << 0 << "\n" << 0 << "\n";
      return 0;
    }
    const bool is_dyn = (std::strcmp(argv[1], "2") == 0);
    constexpr int max_sz = 100;
    int *dyn_mat = nullptr;
    int stat_mat[max_sz][max_sz];
    auto get = [&](std::size_t r, std::size_t c) -> int &
    {
      return is_dyn ? dyn_mat[r * cols + c] : stat_mat[r][c];
    };
    if (is_dyn)
    {
      dyn_mat = new int[rows * cols];
    }
    for (std::size_t i = 0; i < rows; ++i)
    {
      for (std::size_t j = 0; j < cols; ++j)
      {
        if (!(in >> get(i, j)))
        {
          std::cerr << "Input error\n";
          if (is_dyn)
          {
            delete[] dyn_mat;
          }
          return 1;
        }
      }
    }
    std::size_t valid_cols = 0;
    for (std::size_t j = 0; j < cols; ++j)
    {
      bool has_dup = false;
      for (std::size_t i = 1; i < rows; ++i)
      {
        if (get(i, j) == get(i - 1, j))
        {
          has_dup = true;
          break;
        }
      }
      if (!has_dup)
      {
        ++valid_cols;
      }
    }
    int min_sum = std::numeric_limits< int >::max();
    bool found = false;
    const std::ptrdiff_t start_d = -(static_cast< std::ptrdiff_t >(rows) - 1);
    const std::ptrdiff_t end_d = static_cast< std::ptrdiff_t >(cols);
    for (std::ptrdiff_t d = start_d; d < end_d; ++d)
    {
      if (d == 0)
      {
        continue;
      }
      int sum = 0;
      bool has_el = false;
      for (std::size_t i = 0; i < rows; ++i)
      {
        const std::ptrdiff_t j = static_cast< std::ptrdiff_t >(i) + d;
        if (j >= 0 && j < static_cast< std::ptrdiff_t >(cols))
        {
          sum += get(i, static_cast< std::size_t >(j));
          has_el = true;
        }
      }
      if (has_el && (!found || sum < min_sum))
      {
        min_sum = sum;
        found = true;
      }
    }
    if (is_dyn)
    {
      delete[] dyn_mat;
    }
    out << valid_cols << "\n" << min_sum << "\n";
    return 0;
  }
}

int main(int argc, char **argv)
{
  return chizhova::run(argc, argv);
}
