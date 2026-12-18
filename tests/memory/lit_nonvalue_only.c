// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a unit whose only literals are at non-value sites (an assert's expansion, a static_assert message, an attribute's argument): no literal block, no implicit atom, no program_start rows. PROOF OF 'Viper byte for byte': this file verifies on the tree before C1 (session 4's binary) as well; the orchestrator compares scripts/regen_vpr.py's .vpr and .map of this file under the pre-C1 binary and under C1's (scripts/vprdiff.py), and greps the C1 .vpr for LIT_ (none)
// Pre-registered from record 0075 item 8 (Part C1), before any run: verifies in both modes; the Viper has no LIT_ and equals the pre-C1 binary's
#include <assert.h>
#include <cerastes.h>
#include <stddef.h>
static_assert(sizeof(int) >= 2, "int is at least 16 bits");

[[deprecated("use next instead")]] int old_next(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

int next(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  static_assert(1 == 1, "block scope message");
  int y = x + 1;
  assert(y > 0 && y <= 101);
  return y;
}

int main(void)
{
  int v = next(3);
  CERASTES_CHECK(v == 4);
  (void)v;
  return 0;
}
