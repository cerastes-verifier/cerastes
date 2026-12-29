// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0011 (6), ordinary code that the rule accepts: a `htons` of the program's own where no network header is read.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
#include <cerastes.h>

static unsigned short htons(unsigned short x)
    CERASTES_REQUIRES(x < 256)
    CERASTES_ENSURES(r, r == x * 256)
{
  return (unsigned short)(x * 256);
}

int main(void)
    CERASTES_ENSURES(r, r == 256)
{
  return htons(1);  // <- fails
}
