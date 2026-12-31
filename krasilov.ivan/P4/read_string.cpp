#include "read_string.hpp"
#include <cstring>
#include <istream>
#include <new>
#include <stdexcept>
#include <utility>

namespace krasilov {
  namespace {
    bool readPart(std::istream& in, AsciiString& part, const Delimiter is_delimiter)
    {
      part.clear();
      char ch{};
      while (in.get(ch)) {
        if (ch == '\n') {
          return false;
        }
        if (is_delimiter && is_delimiter(ch)) {
          return true;
        }
        part.pushBack(ch);
      }
      if (in.eof() && part.size() != 0) {
        in.clear(in.rdstate() & ~std::ios::failbit);
      }
      return false;
    }
  }

  std::istream& readString(std::istream& in, AsciiString& line)
  {
    readPart(in, line, nullptr);
    return in;
  }

  char* readString(std::istream& in)
  {
    AsciiString line;
    if (!readString(in, line)) {
      return nullptr;
    }
    char* const copy = new (std::nothrow) char[line.size() + 1];
    if (copy) {
      std::memcpy(copy, line.cStr(), line.size() + 1);
    }
    return copy;
  }

  WordArray readWords(std::istream& in, const Delimiter is_delimiter)
  {
    if (!is_delimiter) {
      throw std::invalid_argument("Missing word delimiter");
    }
    WordArray words;
    AsciiString word;
    bool more{true};
    while (more) {
      more = readPart(in, word, is_delimiter);
      if (word.size() != 0) {
        words.append(std::move(word));
      }
    }
    if (in.bad() || (in.fail() && !in.eof())) {
      throw std::runtime_error("Input error");
    }
    return words;
  }
}
