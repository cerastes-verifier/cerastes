// expect: verified
// expect: native-ok
// mode: c23, c++20; platform: linux
// Pins: record 0011 (6), ordinary code that the rule accepts: `#ifndef _` / `#define _(s) gettext(s)` / `#endif`: `#ifndef` does not expand the macro it names, so the 13 names in its list are not read.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
#include <cerastes.h>
#include <libintl.h>

#ifndef _
#define _(s) gettext(s)
#endif

int main(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;  // <- fails
}
