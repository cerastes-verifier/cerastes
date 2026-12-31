// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0011 (6), ordinary code that the rule accepts: `T##_##n` with <string.h>: one `_` of the program's is not two, and no reserved name can be formed from it.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
#include <cerastes.h>
#define FN(T, n) T##_##n
#include <string.h>

int FN(vec, size)(void)
    CERASTES_ENSURES(r, r == 7)
{
  return 7;
}

int main(void)
    CERASTES_ENSURES(r, r == 7)
{
  return FN(vec, size)();  // <- fails
}
