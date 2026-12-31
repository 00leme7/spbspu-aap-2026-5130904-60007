#include <cstddef>
#include <iostream>
#include <new>
#include <stdexcept>

struct ISeqProperty
{
  virtual ~ISeqProperty() = default;
  size_t operator()() const;
  void operator()(int i);
private:
  virtual size_t result() const = 0;
  virtual void next(int i) = 0;
};

size_t ISeqProperty::operator()() const
{
  return result();
}

void ISeqProperty::operator()(int i)
{
  next(i);
}

struct CountAfterMax final: ISeqProperty
{
  CountAfterMax();
private:
  size_t result() const override;
  void next(int i) override;

  int max_;
  size_t count_;
  bool has_elements_;
};

CountAfterMax::CountAfterMax():
  max_(0),
  count_(0),
  has_elements_(false)
{}

size_t CountAfterMax::result() const
{
  if (!has_elements_)
  {
    throw std::logic_error("Sequence is too short");
  }
  return count_;
}

void CountAfterMax::next(int i)
{
  if (!has_elements_ || (i > max_))
  {
    max_ = i;
    count_ = 0;
    has_elements_ = true;
  }
  else
  {
    ++count_;
  }
}

int main()
{
  ISeqProperty* prop = nullptr;
  int status = 0;
  try
  {
    prop = new CountAfterMax;
    ISeqProperty& count_after_max = *prop;
    int number = 0;

    while ((std::cin >> number) && (number != 0))
    {
      count_after_max(number);
    }

    if (std::cin.fail())
    {
      std::cerr << "Invalid input\n";
      status = 1;
    }
    else
    {
      std::cout << count_after_max() << '\n';
    }
  }
  catch (const std::logic_error& e)
  {
    std::cerr << e.what() << '\n';
    status = 2;
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Out of memory\n";
    status = 3;
  }
  delete prop;
  return status;
}
