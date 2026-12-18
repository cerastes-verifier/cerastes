// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a macro of a quoted program header, used in two initializers on one line (`char a[] = HDR, b[] = HDR;`): both arrays hold "hdr"
// Pre-registered from record 0075 item 2 and question 637 (Part A's array initializers share the written-literal predicate; edg-backend-c2's probe pa/m6.c (with m6.h)) (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
#include "headers/lit_macro_init_hdr.h"
static char a[] = HDR, b[] = HDR;
int main(void)
    CERASTES_ENSURES(r, r == 0)
{
  CERASTES_CHECK(sizeof(a) == 4 && sizeof(b) == 4);
  CERASTES_CHECK(a[0] == 'h' && a[1] == 'd' && a[2] == 'r' && a[3] == 0);
  CERASTES_CHECK(b[0] == 'h' && b[1] == 'd' && b[2] == 'r' && b[3] == 0);
  return a[3] + b[3];
}
