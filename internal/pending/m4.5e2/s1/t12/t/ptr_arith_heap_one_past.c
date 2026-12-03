// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 2 (and 0047 item 6): p + 1 on a one-int heap block is one past the end of its object: formed while the block is live (the control of negative/ptr_arith_add_after_free.c)
// Pre-registered from record 0065 item 2, before any run: verifies
#include <cerastes.h>

#include <stdlib.h>

int one_past_heap(void)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  *p = 0;
  [[maybe_unused]] int *e = p + 1;
  free(p);
  return 0;
}
