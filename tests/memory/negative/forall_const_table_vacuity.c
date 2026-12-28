// expect: error check @ L42
// expect: error check @ L48
// expect: error check @ L54
// expect: error check @ L61
// mode: c23, c++20
// twin: tests/memory/forall_const_table.c
// Pins: records 0078 item 7 and 0082: no method that lends a `const` table under a quantified precondition is vacuous
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool ordered_at(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || (0 <= p[i].x && p[i].x <= p[i].y);
}

int upper(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(ordered_at, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r)
{
  (void)n;
  return p[2].y;
}

static const struct P T[3] = {{1, 2}, {3, 4}, {5, 50}};
static const struct P Z[3] = {{1, 2}, {3, 4}};

struct S {
  int n;
  struct P v[3];
};

static const struct S K = {3, {{1, 2}, {3, 4}, {5, 50}}};

void table(void)
{
  upper(T, 3);
  CERASTES_CHECK(false);  // <- here
}

void zero(void)
{
  upper(Z, 3);
  CERASTES_CHECK(false);  // <- here
}

void member(void)
{
  upper(K.v, K.n);
  CERASTES_CHECK(false);  // <- here
}

void local(void)
{
  const struct P t[3] = {{1, 2}, {3, 4}, {5, 50}};
  upper(t, 3);
  CERASTES_CHECK(false);  // <- here
}
