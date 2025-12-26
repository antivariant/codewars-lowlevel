#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

std::string sum_strings(const std::string &a, const std::string &b) {
  std::string x = a;
  std::string y = b;
  std::string res = "";
  int carrier = 0;
  int max_len = std::max(x.size(), y.size());
  int size_dif = std::abs((int)x.size() - (int)y.size());

  // make string same size, fill with 0 from left
  if (x.size() > y.size()) {
    y.insert(0, size_dif, '0');
  } else if (y.size() > x.size()) {
    x.insert(0, size_dif, '0');
  }

  // складываем в столбик (addition by position + carrier)
  for (int i = max_len; i > 0; i--) {
    int numsum = (x[i - 1] - 48) + (y[i - 1] - 48) + carrier;
    if (numsum > 9) {
      carrier = 1;
      numsum -= 10;
    } else {
      carrier = 0;
    }

    res += std::to_string(numsum);
  }

  // carrier from highest digit
  if (carrier == 1) {
    res += "1";
  }

  std::reverse(res.begin(), res.end());
  return res;
}
