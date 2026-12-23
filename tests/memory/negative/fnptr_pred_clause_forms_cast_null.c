// expect: error fold @ L41
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_clause_forms.c
// Pins: record 0076 item 9 (D2): the cast form of the null constant owes its row at `fold`
// Pre-registered from record 0076 item 9 before the run of M4.7 session 4; checked against it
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
};

CERASTES_PREDICATE bool ops(struct ops *o)
{
  return cerastes_owns_block(o) && o->a != NULL && o->b != 0 && 0 != o->c && o->d != (fn_t *)0;
}

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops *create(void)
    CERASTES_ENSURES(r, ops(r))
{
  struct ops *o = (struct ops *)malloc(sizeof(struct ops));
  if (o == NULL) {
    abort();
  }
  o->a = inc;
  o->b = inc;
  o->c = inc;
  o->d = NULL;
  CERASTES_FOLD(ops(o));  // <- here
  return o;
}

int run(struct ops *o, int x)
    CERASTES_REQUIRES(ops(o))
    CERASTES_ENSURES(r, ops(o))
{
  CERASTES_UNFOLD(ops(o));
  int a = o->a(x);
  int b = o->b(a);
  int c = o->c(b);
  int d = o->d(c);
  CERASTES_FOLD(ops(o));
  return d;
}
