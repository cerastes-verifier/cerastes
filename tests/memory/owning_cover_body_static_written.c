// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a static structure whose field is not owning covers the result and carries no block: the clause written by hand is proved at the return and hands the block out
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: verified in both modes; on the frozen base leak (a false alarm)
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data;
  int n;
};

struct buf *where(void)
    CERASTES_ENSURES(r, cerastes_owns(*r))
    CERASTES_ENSURES(r, r->data == NULL || cerastes_owns_block(r->data))
{
  static struct buf s;
  s.data = (int *)malloc(sizeof(int));
  if (s.data != NULL) {
    *s.data = 1;
  }
  return &s;
}
