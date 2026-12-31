// expect: driver-refused _GLIBCXX_DEBUG
// mode: c++20
// twin: tests/scalar/compiler_gxx_library.cpp
// verify-options: --compiler=wrong_debug
// Pins: record 0083 item 3 (2163): a compiler whose own configuration sets a switch of the library builds another program than the one cerastes would read, and is refused. The claim of this program is right for the ordinary library, so that the refusal alone stops it.
#include <string_view>
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n >= 0 && n <= 100)
    CERASTES_ENSURES(r, r == n + 8)
{
  return n + static_cast<int>(sizeof(std::string_view::reverse_iterator));
}

int main() CERASTES_ENSURES(r, r == 0) { return f(1) == 1 + 8 ? 0 : 1; }
