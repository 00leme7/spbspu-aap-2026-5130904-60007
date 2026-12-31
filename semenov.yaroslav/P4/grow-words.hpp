#ifndef GROW_WORDS_HPP
#define GROW_WORDS_HPP

#include "ascii-string.hpp"

namespace semenov
{
  void appendWord(std::unique_ptr< AsciiString[] >& words, std::size_t& count, AsciiString&& word);
}

#endif
