// expect: rejected cerastes-unsupported_declaration @ L21
// mode: c23, c++20
// twin: tests/memory/static_local_ext_same_type_leaf.c
// Pins: record 0076 item 19: an output of a type the handed-out local holds no part of (`short` beside two `long` leaves) refuses the local too: a function of another file may return the address as a `short*` through a `void *`
// Pre-registered from record 0076 item 19 before Part S's code (session 6); an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct two
{
  long a;
  long b;
};

short* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct two* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct two s;  // <- here
  return &s;
}

int use(void)
{
  short* p = get();
  struct two* q = where();
  q->b = 3;
  *p = 5;
  CERASTES_CHECK(*p == 5);
  return 0;
}
