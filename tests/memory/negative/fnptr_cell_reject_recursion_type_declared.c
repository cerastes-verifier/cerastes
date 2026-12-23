// expect: rejected cerastes-function_pointer_recursion @ L33
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_type_reaches_type.c
// Pins: record 0076 item 8 (Audit C F1), two levels through a function without a body: `run_it` may call `give` through the structure and then the callback that `give` stored, which is `f`
#include <cerastes.h>
#include <stddef.h>

typedef int plain_fn(int x);

struct ops3 {
  plain_fn *cb3;
};

typedef void k2_fn(struct ops3 *out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out));

struct ops2 {
  k2_fn *cb2;
};

// Another unit defines it.
void run_it(struct ops2 *o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o));

static int f(int x);

static void give(struct ops3 *out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out))
{
  out->cb3 = f;  // <- here
}

static int f(int x)
{
  struct ops2 o = {give};
  run_it(&o);
  return x;
}

int use(int x)
{
  return f(x);
}
