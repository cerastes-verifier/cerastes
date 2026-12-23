// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: the caller's own object, which cannot be the handed-out `spare`, is given for good to a declared-only function, also through the pointer `where` returned
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct obj
{
  int v;
};

void obj_delete(struct obj* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(true);

struct obj* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct obj spare;
  return &spare;
}

void use(struct obj* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  struct obj* q = where();
  if (p == q)
  {
    obj_delete(q);
    abort();
  }
}
