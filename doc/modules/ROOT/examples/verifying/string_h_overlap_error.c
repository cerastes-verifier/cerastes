// expect: error permission @ L14
// mode: c23, c++20
// memcpy needs the two byte ranges apart: here they share a[2].
// Derived from tests/vlibc/negative/string_memcpy_overlap.c.
// tag::source[]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

int halves(void)
    CERASTES_ENSURES(r, r == 1)
{
  char a[6] = {1, 2, 3, 0, 0, 0};
  memcpy(&a[2], &a[0], 3);
  return a[3] == 1 && a[5] == 3;
}
// end::source[]
