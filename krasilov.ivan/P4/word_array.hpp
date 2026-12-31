#ifndef WORD_ARRAY_HPP
#define WORD_ARRAY_HPP

#include <cstddef>
#include <memory>
#include "ascii_string.hpp"

namespace krasilov {
  class WordArray {
  public:
    void append(AsciiString&& word);
    std::size_t size() const noexcept;
    const AsciiString& operator[](std::size_t index) const;

  private:
    std::unique_ptr< AsciiString[] > words_;
    std::size_t size_{0};
    std::size_t capacity_{0};
  };
}

#endif
