// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the same structure in a function that hands it out to nobody: nothing covers it, the result is neither leaf, and the block of `*r` is the caller's, which frees it
// Pre-registered from record 0055 item 3 ("The read of a covered place") and record 0076 item 8 before the merge of S16's main; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct cell
{
  int* m;
  int* k;
  int n;
};

int** get(CERASTES_OWNING int** p)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

int tick(void)
{
  static struct cell s;
  s.n = 1;
  s.k = NULL;
  int* c = NULL;
  int** q = get(&c);
  CERASTES_CHECK(q != &s.m);
  CERASTES_CHECK(q != &s.k);
  free(*q);
  return s.n > 0;
}
