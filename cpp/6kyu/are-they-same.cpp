#include <vector>

class Same {
public:
  static bool comp(std::vector<int> &a, std::vector<int> &b) {
    if (a.size() != b.size())
      return false;
    if (a.size() == 0 && b.size() == 0)
      return true;

    std::sort(a.begin(), a.end(),
              [](int x, int y) { return std::abs(x) < std::abs(y); });

    std::sort(b.begin(), b.end());

    for (unsigned long i = 0; i < a.size(); i++) {

      if (a[i] * a[i] != b[i]) {
        std::cout << "====================\n";
        std::cout << "a={";
        for (unsigned long j = 0; j < a.size(); j++) {
          std::cout << a[j] << ", ";
        }
        std::cout << "}\n b={";
        for (unsigned long j = 0; j < b.size(); j++) {
          std::cout << b[j] << ", ";
        }
        std::cout << "}\n";

        return false;
      }
    }

    return true;
  }
};
