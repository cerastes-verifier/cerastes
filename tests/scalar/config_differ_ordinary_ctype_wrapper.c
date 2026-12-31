// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0011 (6), ordinary code that the rule accepts: a guarded wrapper, `#define TOLOWER(c) tolower(c)`, that the program does not expand.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
#include <cerastes.h>
#include <ctype.h>

#ifndef TOLOWER
#define TOLOWER(c) tolower((unsigned char)(c))
#endif

int main(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;  // <- fails
}
