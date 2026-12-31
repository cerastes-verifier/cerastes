// expect: verified
// expect: native-ok
// mode: c++20
// verify-options: --compiler=gxx_like
// Pins: record 0083 item 3 (questions 2110, 2132): `--compiler=` chooses the row of the table by asking. The stand-in compiler answers with libstdc++, whose `std::string_view::reverse_iterator` holds one pointer: 8 bytes (the other library: 16).
#include <string_view>
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n >= 0 && n <= 100)
    CERASTES_ENSURES(r, r == n + 8)
{
  return n + static_cast<int>(sizeof(std::string_view::reverse_iterator));
}

int main() CERASTES_ENSURES(r, r == 0) { return f(1) == 1 + 8 ? 0 : 1; }
