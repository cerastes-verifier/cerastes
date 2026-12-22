// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (B), the type test: a handed-out pointer local cannot be a whole structure output, although a member has its type: accepted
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

int** where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int* last = NULL;
  return &last;
}

int use(void)
{
  struct buf* p = get();
  if (p != NULL)
  {
    free(p->data);
    p->data = NULL;
  }
  return 0;
}
