// expect: rejected cerastes-ambiguous_source_text @ tests/scalar/headers/include_next_spellings.h:L3
// expect: rejected cerastes-ambiguous_source_text @ tests/scalar/headers/include_next_spellings.h:L4
// expect: rejected cerastes-ambiguous_source_text @ tests/scalar/headers/include_next_spellings.h:L5
// expect: rejected cerastes-ambiguous_source_text @ tests/scalar/headers/include_next_spellings.h:L6
// expect: rejected cerastes-ambiguous_source_text @ tests/scalar/headers/include_next_spellings.h:L7
// mode: c23, c++20
// Pins: record 0011, amendment of 2026-12-28, (1) (question 2142): `#include_next` in a file of the program is refused at the directive in every spelling: plain, with blanks, with a comment between the `#` and the name, as a digraph `%:`, across a line splice. Pre-registered from record 0011, amendment of 2026-12-28 (record 0083 item 11), before edg-backend-B's rule stood.
// twin: tests/scalar/source_include_next_lookalikes.c
#include <cerastes.h>
#include "../headers/include_next_spellings.h"

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
