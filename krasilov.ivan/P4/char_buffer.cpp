#include "char_buffer.hpp"

#include <limits>
#include <new>

namespace krasilov {

  constexpr std::size_t INITIAL_CAPACITY = 16;
  constexpr std::size_t GROWTH_FACTOR = 2;

  bool reserveBuffer(char *& buffer, std::size_t & capacity, const std::size_t used, const std::size_t required)
  {
    if (required <= capacity) {
      return true;
    }
    if (used > capacity) {
      return false;
    }

    std::size_t new_capacity = capacity;
    if (new_capacity == 0) {
      new_capacity = INITIAL_CAPACITY;
    }

    const std::size_t max_capacity = std::numeric_limits< std::size_t >::max();
    while (new_capacity < required) {
      if (new_capacity > max_capacity / GROWTH_FACTOR) {
        new_capacity = required;
        break;
      }
      new_capacity *= GROWTH_FACTOR;
    }

    char * const new_buffer = new (std::nothrow) char[new_capacity];
    if (new_buffer == nullptr) {
      return false;
    }

    for (std::size_t i = 0; i < used; ++i) {
      new_buffer[i] = buffer[i];
    }

    delete[] buffer;
    buffer = new_buffer;
    capacity = new_capacity;
    return true;
  }

}
