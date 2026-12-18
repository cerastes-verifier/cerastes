// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (b) with item 14 (`memset` over a counted block as a range): `memset(p, 0, n)` of a `malloc(n)` block gives every cell the value 0 (the contract's quantified row), so the first and the last slot read 0, and the block is freed whole
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes; UNSURE: the instantiation of `memset`'s quantified row at the two slots
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int cleared(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  memset(p, 0, n);
  int first = p[0];
  int last = p[n - 1];
  CERASTES_CHECK(first == 0 && last == 0);
  free(p);
  return first + last;
}
