// expect: rejected cerastes-unsupported_declaration @ L21
// mode: c23, c++20
// Pins: record 0076 item 19 (question 738, the owner's 804): beside the handed-out `int*` local `last` the declared-only `get` returns a `struct buf*`; a function of another file may keep the address that where gives away and return it as a `struct buf*` through a `void *` (`void *p = where(); return p;`), and the typed model takes the two for two objects, so the local is refused at its declaration
// Pre-registered before Part S's code (session 6): the expectation changed from `verified` (question 804)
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
  static int* last = NULL;  // <- here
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
