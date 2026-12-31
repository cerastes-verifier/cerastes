// expect: verified
// expect: native-ok
// mode: c++20
// verify-options: --compiler=clangxx_libcxx_like
// Pins: record 0083 item 3 (questions 2110, 2132): `--compiler=` chooses the row of the table by asking. The stand-in compiler answers with libc++, whose `std::string_view::reverse_iterator` holds a second, unused pointer beside its own: 16 bytes (the other library: 8).
#include <string_view>
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n >= 0 && n <= 100)
    CERASTES_ENSURES(r, r == n + 16)
{
  return n + static_cast<int>(sizeof(std::string_view::reverse_iterator));
}

int main() CERASTES_ENSURES(r, r == 0) { return f(1) == 1 + 16 ? 0 : 1; }
