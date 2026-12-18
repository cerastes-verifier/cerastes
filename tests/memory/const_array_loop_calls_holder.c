// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop whose only memory is a call of a holder: it carries K's group (S61's ro_loop_call: a loop that only calls a holder must carry what the callee holds)
// Pre-registered from record 0075 items 9 and 11 (b) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 5, 9};

int get(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 9)
{
  return K[i];
}

int main(void)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= s && s <= 9 * i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += get((size_t)i);
    i += 1;
  }
  CERASTES_CHECK(s <= 27);
  return s - s;
}
