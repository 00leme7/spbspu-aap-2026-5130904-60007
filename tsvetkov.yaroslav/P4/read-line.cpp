#include "read-line.hpp"
#include <utility>
#include "array-expansion.hpp"

std::istream& tsvetkov::getline(std::istream& in, String& str)
{
  str.clear();
  char c = 0;
  bool read = false;
  while (in.get(c))
  {
    read = true;
    if (c == '\n')
    {
      break;
    }
    str.pushBack(c);
  }
  if (read && in.eof())
  {
    in.clear(std::ios::eofbit);
  }
  return in;
}

tsvetkov::String* tsvetkov::readWords(std::istream& in, std::size_t& n, int (*sep)(int))
{
  n = 0;
  String* words = nullptr;
  String word;
  char c = 0;
  bool more = true;
  try
  {
    while (more)
    {
      more = false;
      if (in.get(c) && c != '\n')
      {
        more = true;
      }
      const unsigned char ch = c;
      if (more && sep(ch) == 0)
      {
        word.pushBack(c);
      }
      else if (!word.empty())
      {
        words = expand(words, n);
        words[n] = std::move(word);
        word = String();
        n++;
      }
    }
  }
  catch (...)
  {
    delete[] words;
    throw;
  }
  return words;
}
