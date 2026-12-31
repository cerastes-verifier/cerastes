// expect: verified
// expect: native-ok
// mode: c++20
// verify-options: --stdlib=libc++
// Pins: record 0083 item 7 (question 2159): the twin: with libc++ `sizeof(std::string)` is 24, so that the pointer offset is 3 and `b[3]` is written.
#include <string_view>
#include <string>
#include <cerastes.h>

int f([[maybe_unused]] int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 7)
{
  int b[5] = {};
  int* p = &b[(int)sizeof(std::string) / 8];
  *p = 7;
  return b[3];
}

int main() CERASTES_ENSURES(r, r == 0) { return f(1) == 7 ? 0 : 1; }
