#include <string>
#include <vector>

std::string likes(const std::vector<std::string> &names) {
  const std::string postfix_01user = " likes this";
  const std::string postfix_2more_user = " like this";
  const int len = names.size();
  std::string root = "";
  switch (len) {
  case 0:
    root = "no one" + postfix_01user;
    break;
  case 1:
    root = names[0] + postfix_01user;
    break;
  case 2:
    root = names[0] + " and " + names[1] + postfix_2more_user;
    break;
  case 3:
    root = names[0] + ", " + names[1] + " and " + names[2] + postfix_2more_user;
    break;
  default:
    if (len > 3)
      root = names[0] + ", " + names[1] + " and " + std::to_string(len - 2) +
             " others" + postfix_2more_user;
    break;
  }
  return root;
}
