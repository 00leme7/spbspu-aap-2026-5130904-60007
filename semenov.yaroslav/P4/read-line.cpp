#include "read-line.hpp"
#include "grow-words.hpp"

#include <istream>
#include <utility>

namespace semenov
{
  std::istream& readLine(std::istream& input, AsciiString& line)
  {
    line = AsciiString();
    char value = '\0';
    while (input.get(value) && value != '\n')
    {
      line.insert(line.size(), value);
    }
    if (input.eof() && !input.bad() && line.size() != 0)
    {
      input.clear(input.rdstate() & ~std::ios::failbit);
    }
    return input;
  }

  std::istream& readLine(
      std::istream& input, std::unique_ptr< AsciiString[] >& words, std::size_t& count, int (*const is_separator)(int))
  {
    words.reset();
    count = 0;
    AsciiString word;
    char value = '\0';
    bool read = false;
    while (input.get(value) && value != '\n')
    {
      read = true;
      if (!is_separator(static_cast< unsigned char >(value)))
      {
        word.insert(word.size(), value);
      }
      else if (word.size() != 0)
      {
        appendWord(words, count, std::move(word));
      }
    }
    if (word.size() != 0)
    {
      appendWord(words, count, std::move(word));
    }
    if (input.eof() && !input.bad() && read)
    {
      input.clear(input.rdstate() & ~std::ios::failbit);
    }
    return input;
  }
}
