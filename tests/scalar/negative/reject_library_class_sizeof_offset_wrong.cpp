// expect: rejected cerastes-unsupported_expression @ L15
// twin: tests/scalar/constant_written_literals.cpp
// Pins: record 0084, row 40 (N/u09) of the 62 wrong programs: `sizeof` of a class of the library as a pointer offset (record 0020, question 1615)
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <string_view>
#include <string>
#include <cerastes.h>

// row 40 (N/u09): `sizeof(std::string)` is 24 in the front end's libc++ and 32 in libstdc++: g++ 16 returns 0 (`b[3]` was not written), clang 21 with libc++ returns 7
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 7)
{
  int b[5] = {};
  int* p = &b[(int)sizeof(std::string) / 8];  // <- here
  *p = 7;
  return b[3];
}

int main() { return f(1) == 7 ? 0 : 1; }
