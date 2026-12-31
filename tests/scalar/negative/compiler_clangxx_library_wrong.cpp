// expect: error postcondition @ L13
// mode: c++20
// twin: tests/scalar/compiler_clangxx_library.cpp
// verify-options: --compiler=clangxx_libcxx_like
// Pins: record 0083 item 3, twin: the other library's size. Had cerastes read it in place of the libc++ that the compiler answers, this would verify.
#include <string_view>
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n >= 0 && n <= 100)
    CERASTES_ENSURES(r, r == n + 8)
{
  return n + static_cast<int>(sizeof(std::string_view::reverse_iterator));  // <- here
}

int main() CERASTES_ENSURES(r, r == 0) { return f(1) == 1 + 8 ? 0 : 1; }
