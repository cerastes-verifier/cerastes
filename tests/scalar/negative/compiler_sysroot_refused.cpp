// expect: driver-refused reads the C headers from
// mode: c++20
// twin: tests/scalar/compiler_gxx_library.cpp
// verify-options: --compiler=wrong_sysroot
// Pins: record 0083 item 3 (question 2110): a compiler whose other directories are not cerastes's own, as behind `--sysroot`, is refused, and nothing is verified: the same program as the twin.
#include <string_view>
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n >= 0 && n <= 100)
    CERASTES_ENSURES(r, r == n + 8)
{
  return n + static_cast<int>(sizeof(std::string_view::reverse_iterator));
}

int main() CERASTES_ENSURES(r, r == 0) { return f(1) == 1 + 8 ? 0 : 1; }
