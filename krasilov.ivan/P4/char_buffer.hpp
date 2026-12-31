#ifndef CHAR_BUFFER_HPP
#define CHAR_BUFFER_HPP

#include <cstddef>

namespace krasilov {

  bool reserveBuffer(char *& buffer, std::size_t & capacity, std::size_t used, std::size_t required);

}

#endif
