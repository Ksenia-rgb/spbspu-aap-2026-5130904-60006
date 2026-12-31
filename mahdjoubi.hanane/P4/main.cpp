#include <cstddef>
#include <cstdlib>
#include <iostream>

namespace mahdjoubi {

 
  char * read_line(std::istream & in, std::size_t & len) {
    std::size_t cap = 16;
    len = 0;
    char * buf = static_cast< char * >(std::malloc(cap));
    if (!buf) {
      return nullptr;
    }
    char c = 0;
    while (in.get(c) && c != '\n') {
      if (len + 1 >= cap) { 
        std::size_t new_cap = cap * 2;
        char * tmp = static_cast< char * >(std::malloc(new_cap));
        if (!tmp) {
          std::free(buf);
          return nullptr;
        }
        for (std::size_t i = 0; i < len; ++i) {
          tmp[i] = buf[i];
        }
        std::free(buf);
        buf = tmp;
        cap = new_cap;
      }
      buf[len++] = c;
    }
    buf[len] = '\0';
    return buf;
  }

  std::size_t str_len(const char * s) noexcept {
    std::size_t n = 0;
    while (s[n] != '\0') {
      ++n;
    }
    return n;
  }


  int has_char(const char * s, char c) noexcept {
    for (; *s != '\0'; ++s) {
      if (*s == c) {
        return 1;
      }
    }
    return 0;
  }

  
  char * common_symbols(char * dest, const char * s1, const char * s2) noexcept {
    std::size_t k = 0;
    for (std::size_t i = 0; s1[i] != '\0'; ++i) {
      if (has_char(s2, s1[i])) {
        dest[k++] = s1[i];
      }
    }
    dest[k] = '\0';
    return dest;
  }

  
  char * repeated_symbols(char * dest, const char * s) noexcept {
    std::size_t k = 0;
    dest[0] = '\0';
    for (std::size_t i = 0; s[i] != '\0'; ++i) {
      char c = s[i];
      if (!has_char(dest, c) && has_char(s + i + 1, c)) {
        dest[k++] = c;
        dest[k] = '\0';
      }
    }
    return dest;
  }

}

int main() {
  std::size_t len = 0;
  char * line = mahdjoubi::read_line(std::cin, len);
  if (!line) {
    std::cerr << "memory error\n";
    return 1;
  }

  char * out = static_cast< char * >(std::malloc(len + 1));
  if (!out) {
    std::free(line);
    std::cerr << "memory error\n";
    return 1;
  }

  mahdjoubi::common_symbols(out, line, "abc_ef");
  std::cout << out << '\n';

  mahdjoubi::repeated_symbols(out, line);
  std::cout << out << '\n';

  std::free(out);
  std::free(line);
  return 0;
}
