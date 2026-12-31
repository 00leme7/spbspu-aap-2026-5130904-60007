#include "grow-words.hpp"

#include <utility>

void semenov::appendWord(std::unique_ptr< AsciiString[] >& words, std::size_t& count, AsciiString&& word)
{
  std::unique_ptr< AsciiString[] > next(new AsciiString[count + 1]);
  for (std::size_t i = 0; i < count; ++i)
  {
    next[i] = std::move(words[i]);
  }
  next[count] = std::move(word);
  words = std::move(next);
  ++count;
}
