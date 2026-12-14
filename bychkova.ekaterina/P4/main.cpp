#include <cctype>
#include <cstddef>
#include <iostream>

namespace {
  int hasRepeat(const char *str) noexcept
  {
    if (str == nullptr || str[0] == '\0') {
      return 0;
    }
    for (std::size_t i = 1; str[i] != '\0'; ++i) {
      if (str[i] == str[i - 1]) {
        return 1;
      }
    }
    return 0;
  }

  void findMissing(const char *str, char *out) noexcept
  {
    constexpr std::size_t alpha_len = 26;
    bool present[alpha_len] = {};
    for (std::size_t i = 0; str[i] != '\0'; ++i) {
      const unsigned char ch = static_cast< unsigned char >(str[i]);
      if (std::isalpha(ch) != 0) {
        const char lower = static_cast< char >(std::tolower(ch));
        present[static_cast< std::size_t >(lower - 'a')] = true;
      }
    }
    std::size_t pos = 0;
    for (std::size_t i = 0; i < alpha_len; ++i) {
      if (!present[i]) {
        out[pos++] = static_cast< char >('a' + i);
      }
    }
    out[pos] = '\0';
  }
}

int main()
{
  std::size_t cap = 64;
  std::size_t len = 0;
  char *buf = nullptr;
  try {
    buf = new char[cap];
  } catch (...) {
    std::cerr << "memory error\n";
    return 1;
  }

  char ch = '\0';
  std::cin >> std::noskipws;
  while (std::cin >> ch && ch != '\n') {
    if (len + 1 >= cap) {
      const std::size_t next_cap = cap * 2;
      char *next_buf = nullptr;
      try {
        next_buf = new char[next_cap];
      } catch (...) {
        delete[] buf;
        std::cerr << "memory error\n";
        return 1;
      }
      for (std::size_t i = 0; i < len; ++i) {
        next_buf[i] = buf[i];
      }
      delete[] buf;
      buf = next_buf;
      cap = next_cap;
    }
    buf[len++] = ch;
  }
  buf[len] = '\0';

  if (len == 0 && !std::cin) {
    delete[] buf;
    std::cerr << "empty input\n";
    return 1;
  }

  constexpr std::size_t out_size = 27;
  char missing[out_size] = {};
  findMissing(buf, missing);

  std::cout << hasRepeat(buf) << "\n";
  std::cout << missing << "\n";

  delete[] buf;
  return 0;
}
