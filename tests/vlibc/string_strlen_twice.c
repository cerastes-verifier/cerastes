// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14 and the Viper lint's string-call relaxation (session 3): `strlen(a) + strlen(b)` in ONE full expression over two string parameters: the lowering writes the rows of both calls first and the two call lines after them, so the first call stands between the rows of the second (the lint's `_foreign_call_ok`). The result is the sum of the two lengths, below a `size_t` bound that the lengths' own bounds give. This is the main-tier consumer of that relaxation (the only other, `strcmp` plus `strlen`, is in tests/long/vlibc/). The twin is negative/string_strlen_twice_wrong.c
// Pre-registered from record 0075 items 12 to 14 and the lint's relaxation (session 3, test-mutator-10), before any run: verifies in both modes [reasoned: each `strlen` result is `cerastes_strlen` of its string, which the postcondition states; the bound is the sum of the two preconditions' bounds]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

size_t total_len(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b) && cerastes_strlen(a) < 1000 && cerastes_strlen(b) < 1000)
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && r == cerastes_strlen(a) + cerastes_strlen(b) && r < 1999)
{
  return strlen(a) + strlen(b);
}
