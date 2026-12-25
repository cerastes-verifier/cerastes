// expect: error fold @ L57
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_clause_fn_nullable.c
// Pins: record 0076 item 24: the guarded `!= f` clause owes its `fold` row for an object
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct ops {
  int (*on)(int);
  int (*off)(int);
};

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

CERASTES_PREDICATE bool ops(struct ops *o)
{
  return o == NULL || (cerastes_owns_block(o) && o->on == inc && o->off != dec);
}

int use(struct ops *o, int x)
    CERASTES_REQUIRES(ops(o))
    CERASTES_ENSURES(r, ops(o))
{
  if (o == NULL) {
    return x;
  }
  CERASTES_UNFOLD(ops(o));
  CERASTES_CHECK(o->on == inc && o->off != dec);
  int r = o->on(x);
  CERASTES_FOLD(ops(o));
  return r;
}

int main(void)
{
  struct ops *none = NULL;
  CERASTES_FOLD(ops(none));
  int x = use(none, 1);
  CERASTES_UNFOLD(ops(none));
  struct ops *o = (struct ops *)calloc(1, sizeof(struct ops));
  if (o == NULL) {
    abort();
  }
  o->on = inc;
  o->off = dec;
  CERASTES_FOLD(ops(o));  // <- here
  int y = use(o, x);
  CERASTES_UNFOLD(ops(o));
  free(o);
  return y > 0 ? 0 : 1;
}
