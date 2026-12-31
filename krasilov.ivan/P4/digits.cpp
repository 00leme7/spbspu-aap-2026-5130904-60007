#include "digits.hpp"

#include <cctype>
#include <cstddef>

namespace krasilov {

  int hasRepeatingDigits(const char * const str)
  {
    if (str == nullptr) {
      return 0;
    }

    int digits_seen[10] = {};
    for (std::size_t i = 0; str[i] != '\0'; ++i) {
      const unsigned char current = static_cast< unsigned char >(str[i]);
      if (std::isdigit(current) != 0) {
        const std::size_t digit = static_cast< std::size_t >(str[i] - '0');
        if (digits_seen[digit] != 0) {
          return 1;
        }
        digits_seen[digit] = 1;
      }
    }

    return 0;
  }

}
