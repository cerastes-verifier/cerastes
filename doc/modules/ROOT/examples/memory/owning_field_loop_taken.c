// expect: verified
// expect: native-ok
// mode: c23, c++20
// A loop that replaces the structure through the owning pointer's address, and frees the member's block in its first iteration only: the written invariant names the member by the owning pointer itself (decision 0087 item 4).
// tag::source[]
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int len;
};

void buf_renew_taken(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return;
  }
  struct buf **pv = &v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || i != 0 || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL && i == 0) {
      free(v->data);
    }
    if (v != NULL) {
      free(v);
    }
    *pv = (struct buf *)malloc(sizeof(struct buf));
    if (v != NULL) {
      v->len = i;
    }
    i = i + 1;
  }
  if (v != NULL) {
    free(v);
  }
}
// end::source[]
