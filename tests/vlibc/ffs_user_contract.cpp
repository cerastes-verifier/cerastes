// expect: verified
// expect: native-ok
// Pins: 0046 item 7: a user contract on a platform function vlibc does not cover (ffs, of <strings.h>) is accepted beside vlibc's <stdlib.h>; the platform's own attributes are skipped by position (glibc declares ffs `const`; ffs is on the list of names whose definition is refused, record 0076 item 8, not a reserved name of vlibc's, so the user's contract on the declaration is trusted as a system function's is, 0011 item 5; the noexcept helper matches glibc's `__THROW`)
#include <stdlib.h>
#include <strings.h>
#include <cerastes.h>
#include "headers/glibc_noexcept.h"
int ffs(int x) VLIBC_TEST_NOEXCEPT
    CERASTES_REQUIRES(x > -1000)
    CERASTES_ENSURES(r, r >= 0 && r <= 32 && (r == 0) == (x == 0));

int lowest_bit(int v)
    CERASTES_REQUIRES(-100 <= v && v <= 100)
    CERASTES_ENSURES(r, r >= 0)
{
  return ffs(v);
}
