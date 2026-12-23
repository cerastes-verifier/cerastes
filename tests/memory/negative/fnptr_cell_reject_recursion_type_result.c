// expect: rejected cerastes-function_pointer_recursion @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_type_reaches_type.c
// Pins: record 0076 item 8 (Audit C F1): a call through a pointer to `k1_fn`, which another unit gave, with a structure that holds `f`: what runs there may call `f` again
#include <cerastes.h>
#include <stddef.h>

typedef int plain_fn(int x);

struct ops {
  plain_fn *cb;
};

typedef void k1_fn(struct ops *o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o));

// Another unit defines it. What it returns may call the callback of the structure that it is handed.
k1_fn *get_runner(void)
    CERASTES_ENSURES(r, r != NULL);

static int f(int x)
{
  struct ops o = {f};  // <- here
  k1_fn *run = get_runner();
  run(&o);
  return x;
}

int use(int x)
{
  return f(x);
}
