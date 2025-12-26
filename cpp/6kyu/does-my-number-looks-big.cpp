#include <cmath>
bool narcissistic(int value) {
  int value_copy = value;
  int digits = value == 0 ? 1 : std::log10(std::abs(value)) + 1; // 3
  int sum = 0;
  for (int i = digits - 1; i >= 0; --i) // 2 1 0
  {
    int digit = value_copy % 10;             // 3
    int digit_pow = std::pow(digit, digits); // 3**3
    if (digit_pow > value)
      return false;
    value_copy /= 10; // 15
    sum += digit_pow;
  }
  if (sum == value)
    return true;
  else
    return false;
}
