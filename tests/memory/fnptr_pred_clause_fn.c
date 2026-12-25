// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 24: clauses `== f`: either side, `f` and `&f`, a function only declared, one defined after the predicate; after `unfold` each call needs no null test and the identity is known
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct ops {
  int (*a)(int);
  int (*b)(int);
  int (*c)(int);
  int (*d)(int);
  int (*e)(int);
};

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int ext(int x)
    CERASTES_ENSURES(r, r == 0);

int later(int x);

CERASTES_PREDICATE bool ops(struct ops *o)
{
  return cerastes_owns_block(o) && o->a == inc && later == o->b && o->c == &inc && &ext == o->d && o->e == ext;
}

int later(int x)
{
  return x > 0 ? x - 1 : 0;
}

struct ops *create(void)
    CERASTES_ENSURES(r, ops(r))
{
  struct ops *o = (struct ops *)malloc(sizeof(struct ops));
  if (o == NULL) {
    abort();
  }
  o->a = inc;
  o->b = later;
  o->c = inc;
  o->d = ext;
  o->e = ext;
  CERASTES_FOLD(ops(o));
  return o;
}

int run(struct ops *o, int x)
    CERASTES_REQUIRES(ops(o))
    CERASTES_ENSURES(r, ops(o))
{
  CERASTES_UNFOLD(ops(o));
  CERASTES_CHECK(o->a == inc && o->b == later && o->c == inc && o->d == ext && o->e == ext);
  CERASTES_CHECK(o->a != o->b);
  int a = o->a(x);
  int b = o->b(a);
  int c = o->c(b);
  int d = o->d(c);
  int e = o->e(d);
  CERASTES_FOLD(ops(o));
  return e;
}

void refill(struct ops *o, int (*g)(int))
    CERASTES_REQUIRES(ops(o))
    CERASTES_ENSURES(ops(o))
{
  CERASTES_UNFOLD(ops(o));
  if (g == inc) {
    o->a = g;
  }
  CERASTES_FOLD(ops(o));
}
