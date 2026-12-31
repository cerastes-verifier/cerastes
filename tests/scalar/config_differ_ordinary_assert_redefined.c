// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0011 (6), ordinary code that the rule accepts: `#undef assert` and an `assert` of the program's own after <assert.h>, behind `#ifdef assert`.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
#include <cerastes.h>
#include <assert.h>

#ifdef assert
#undef assert
#endif
#define assert(c) ((void)0)

int f(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x)
{
  assert(x > 0);
  return x;  // <- fails
}

int main(void)
{
  return f(0);
}
