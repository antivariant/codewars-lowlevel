#include <iostream>
#include <regex>
#include <string>
#include <vector>

std::string to_camel_case(std::string text) {
  if (text.size() == 0)
    return "";

  std::regex delimeter("_|-");
  std::sregex_token_iterator iterator(text.begin(), text.end(), delimeter, -1);
  std::sregex_token_iterator end;

  std::vector<std::string> splitted;
  for (; iterator != end; ++iterator) {
    splitted.push_back(*iterator);
  }

  std::string result = splitted[0];
  for (int i = 1; i < splitted.size(); i++) {
    splitted[i][0] = std::toupper(splitted[i][0]);
    result += splitted[i];
  }

  return result;
}
