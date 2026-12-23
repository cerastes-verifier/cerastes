// expect: error function-type:precondition @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_init_impl.c
// Pins: record 0076 item 9: an implementer in a structure leaf's static initializer needs more than the type gives (`x > 0` under `x >= 0`): `function-type:precondition` at the initializer (the plain `any_fn` is unused)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int any_fn(int x);

typedef int nat_fn(int x)
    CERASTES_REQUIRES(x >= 0);

static int pos(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}

struct slot {
  nat_fn *f;
  int k;
};

static struct slot s = {pos, 0};  // <- here

int main(void)
{
  return s.f != NULL && s.k == 0;
}
