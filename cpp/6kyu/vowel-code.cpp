#include <string>

std::string process(std::string inp, int alg) {

  const std::string repl = "aeiou";

  for (int i = 0; i < repl.length(); i++) {
    for (int j = 0; j < inp.length(); j++) {
      // encode
      if (alg == 1) {
        if (inp[j] == repl[i]) {
          inp[j] = '1' + i;
        }
      }
      // decode
      if (alg == 0) {
        if (inp[j] == '1' + i) {
          inp[j] = repl[i];
        }
      }
    }
  }
  return inp;
}

std::string encode(const std::string &inp) { return process(inp, 1); }

std::string decode(const std::string &inp) { return process(inp, 0); }
