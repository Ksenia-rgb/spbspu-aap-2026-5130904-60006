#include <cstddef>
#include <cctype>
#include <iostream>
#include <limits>
#include <new>
namespace chizhova {
char* formMissingLetters(const char* source, char* destination)
{
  int present[26] = {0};
  for (std::size_t i = 0; source[i] != '\0'; ++i) {
    const unsigned char symbol = static_cast<unsigned char>(source[i]);
    if (std::isalpha(symbol) != 0) {
      const unsigned char lower = static_cast<unsigned char>(std::tolower(symbol));
      present[lower - 'a'] = 1;
    }
  }
  std::size_t index = 0;
  for (int i = 0; i < 26; ++i) {
    if (present[i] == 0) {
      destination[index] = static_cast<char>('a' + i);
      ++index;
    }
  }
  destination[index] = '\0';
  return destination;
}
int hasCommonChars(const char* first, const char* second)
{
  int ascii_map[256] = {0};
  for (std::size_t i = 0; first[i] != '\0'; ++i) {
    const unsigned char index = static_cast<unsigned char>(first[i]);
    ascii_map[index] = 1;
  }
  for (std::size_t i = 0; second[i] != '\0'; ++i) {
    const unsigned char index = static_cast<unsigned char>(second[i]);
    if (ascii_map[index] == 1) {
      return 1;
    }
  }
  return 0;
}
char* readLine(std::istream& input, std::size_t& capacity)
{
  char* buffer = new char[capacity];
  std::size_t length = 0;
  char symbol = 0;
  while (input.get(symbol) && symbol != '\n') {
    if (length + 1 >= capacity) {
      const std::size_t new_capacity = capacity * 2;
      char* const extended = new char[new_capacity];
      for (std::size_t i = 0; i < length; ++i) {
        extended[i] = buffer[i];
      }
      delete[] buffer;
      buffer = extended;
      capacity = new_capacity;
    }
    buffer[length] = symbol;
    ++length;
  }
  buffer[length] = '\0';
  return buffer;
}
} // namespace chizhova
int main()
{
  const std::size_t default_capacity = 16;
  const std::size_t alphabet_size = 27;
  std::size_t first_capacity = default_capacity;
  std::size_t second_capacity = default_capacity;
  char* first = nullptr;
  char* second = nullptr;
  char* transformed = nullptr;
  try {
    first = chizhova::readLine(std::cin, first_capacity);
    second = chizhova::readLine(std::cin, second_capacity);
    if (first[0] == '\0' || second[0] == '\0') {
      std::cerr << "Error: empty input" << std::endl;
      delete[] first;
      delete[] second;
      return 1;
    }
    transformed = new char[alphabet_size];
    std::cout << chizhova::formMissingLetters(first, transformed) << std::endl;
    std::cout << chizhova::hasCommonChars(first, second) << std::endl;
  } catch (const std::bad_alloc&) {
    std::cerr << "Memory allocation failed" << std::endl;
    delete[] first;
    delete[] second;
    delete[] transformed;
    return 2;
  }
  delete[] first;
  delete[] second;
  delete[] transformed;
  return 0;
}
