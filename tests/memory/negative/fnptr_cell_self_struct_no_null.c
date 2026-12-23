// expect: error null-dereference @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_self_struct.c
// Pins: record 0076 item 9: the call of a member of a self-referential type without the null fact
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct counter;

typedef int get_fn(const struct counter *self);

struct counter {
  get_fn *get;
  int value;
};

int call(const struct counter *c)
    CERASTES_REQUIRES(cerastes_reads(c->get))
    CERASTES_ENSURES(r, cerastes_reads(c->get))
{
  return c->get(c);  // <- here
}
