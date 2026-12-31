#include "read-words.hpp"

#include <utility>

himich::String* himich::readWords(std::istream& in, std::size_t& count, bool (*is_delimiter)(char))
{
  String* words = nullptr;
  std::size_t size = 0;
  String word;

  try {
    while (getWord(in, word, is_delimiter)) {
      String* const new_words = new String[size + 1];
      for (std::size_t i = 0; i < size; ++i) {
        new_words[i] = std::move(words[i]);
      }
      new_words[size].swap(word);
      delete[] words;
      words = new_words;
      ++size;
    }
  } catch (...) {
    delete[] words;
    throw;
  }

  count = size;
  return words;
}
