#include <cstddef>
#include <iostream>
#include <stdexcept>

namespace chinikov
{
  struct ISeqProperty
  {
    std::size_t operator()() const;
    void operator()(int i);
    virtual ~ISeqProperty() = default;

  private:
    virtual std::size_t result() const = 0;
    virtual void next(int i) = 0;
  };

  struct SequenceCounter: ISeqProperty
  {
    SequenceCounter();

  private:
    std::size_t count_;
    int max_;

    std::size_t result() const override;
    void next(int i) override;
  };

  void findCntMax(int& exit_code);
}

int main()
{
  int exit_code = 0;
  chinikov::findCntMax(exit_code);

  if (exit_code == 1)
  {
    std::cerr << "Input data cannot be identified" << "\n";
    return 1;
  }
  else if (exit_code == 2)
  {
    return 2;
  }
  else
  {
    return 0;
  }
}

std::size_t chinikov::ISeqProperty::operator()() const
{
  return result();
}

void chinikov::ISeqProperty::operator()(int i)
{
  next(i);
}

chinikov::SequenceCounter::SequenceCounter():
  count_{0},
  max_{0}
{}

void chinikov::SequenceCounter::next(int next)
{
  if (count_ == 0 || next > max_)
  {
    max_ = next;
    count_ = 1;
  }
  else if (next == max_)
  {
    count_++;
  }
}

std::size_t chinikov::SequenceCounter::result() const
{
  if (count_ == 0)
  {
    throw std::logic_error("Not enough numbers");
  }
  return count_;
}

void chinikov::findCntMax(int& exit_code)
{
  ISeqProperty* const prop = new SequenceCounter();
  int i = 0;

  while ((std::cin >> i) && (i != 0))
  {
    (*prop)(i);
  }

  if (std::cin.fail() && !std::cin.eof())
  {
    delete prop;
    exit_code = 1;
    return;
  }

  try
  {
    std::cout << (*prop)() << "\n";
  }
  catch (const std::logic_error&)
  {
    delete prop;
    if (std::cin.eof())
    {
      exit_code = 1;
      return;
    }
    std::cerr << "Error: not enough numbers" << "\n";
    exit_code = 2;
    return;
  }
  catch (...)
  {
    delete prop;
    throw;
  }

  delete prop;
}
