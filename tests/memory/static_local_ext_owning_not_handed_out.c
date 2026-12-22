// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: an `owning` `static` structure nobody hands out beside a declared-only function that returns one of its type: accepted (the first form of the rule refused it: a RULE CHANGE); the result is not `s` and its block is the caller's
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf
{
  int* data CERASTES_OWNING;
  int n;
};

struct buf* get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

int use(void)
{
  static struct buf s;
  struct buf* p = get();
  if (p != NULL)
  {
    CERASTES_CHECK(p != &s);
    free(p->data);
    p->data = NULL;
  }
  return s.n > 0;
}
