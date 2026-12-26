// expect: verified
// expect: native-ok
// mode: c++20
// Pins: M5b's question 1605 (records 0044 item 6 and 0063 item 14): `sizeof` of an array member of a braced temporary is the size of the array, two `int`s (8)
// Pre-registered from records 0044 item 6 and 0063 item 14 before the test's first run: verifies. CORRECTED after the first run (question 160): the contract first compared `r` with `2 * sizeof(int)`, whose conversion of an `int` to `size_t` is its own `conversion` row; it says 8 now
#include <cerastes.h>

struct T {
  int a[2];
};

int width(void)
    CERASTES_ENSURES(r, r == 8)
{
  return sizeof(T{{4, 5}}.a);
}
