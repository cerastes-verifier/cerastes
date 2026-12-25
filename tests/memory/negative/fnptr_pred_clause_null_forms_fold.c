// expect: error fold @ L57
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_clause_null_forms.c
// Pins: record 0076 item 24: the last of the four null members is set: each clause owes its own `fold` row
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int fn_t(int);

struct ops {
  fn_t *a;
  fn_t *b;
  fn_t *c;
  fn_t *d;
  fn_t *run;
};

CERASTES_PREDICATE bool ops(struct ops *o)
{
  return o == NULL || (cerastes_owns_block(o) && o->a == 0 && NULL == o->b && o->c == (fn_t *)0 && 0 == o->d && o->run != NULL);
}

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(struct ops *o, int x)
    CERASTES_REQUIRES(ops(o))
    CERASTES_ENSURES(r, ops(o))
{
  if (o == NULL) {
    return x;
  }
  CERASTES_UNFOLD(ops(o));
  CERASTES_CHECK(o->a == NULL && o->b == NULL && o->c == NULL && o->d == NULL);
  int r = o->run(x);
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
  o->run = inc;
  o->d = inc;
  CERASTES_FOLD(ops(o));  // <- here
  int y = use(o, x);
  CERASTES_UNFOLD(ops(o));
  free(o);
  return y > 0 ? 0 : 1;
}
