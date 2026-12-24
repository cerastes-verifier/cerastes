// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/static_local_ext_same_type_leaf.c
// Pins: record 0076 items 8 and 19: the result of `get` may be `&where()->b`, so the value written through `q` is not known after the write through `p`
// Pre-registered from record 0076 item 19 before Part S's code (session 6); an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct two
{
  long a;
  long b;
};

long* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct two* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct two s;
  return &s;
}

int use(void)
{
  long* p = get();
  struct two* q = where();
  q->b = 3;
  *p = 5;
  CERASTES_CHECK(q->b == 3);  // <- here
  return 0;
}
