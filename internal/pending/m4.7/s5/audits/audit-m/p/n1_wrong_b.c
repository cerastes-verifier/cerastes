#include <cerastes.h>
#include <stddef.h>
typedef int op_fn(int x)
    CERASTES_ENSURES(r, r == x);
struct ops { op_fn *a; op_fn *b; };

op_fn **make(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r != NULL);

static op_fn **get(int k)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct ops s;
  s.a = NULL;
  s.b = NULL;
  op_fn **q = make();
  if (q == &s.a) {
    CERASTES_CHECK(s.a != NULL);
  } else if (q == &s.b) {
    CERASTES_CHECK(s.a != NULL);
  } else {
    CERASTES_CHECK(*q != NULL);
  }
  return k ? &s.a : &s.b;
}

void use(void)
{
  op_fn **p = get(0);
  *p = NULL;
}
