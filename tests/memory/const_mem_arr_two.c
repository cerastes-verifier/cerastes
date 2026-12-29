// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: two atoms of one contract over elements whose every leaf is `const`, on two objects: two ranges, a range and a cell atom, two member-array atoms
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct key {
  const int a;
  const int b;
};

struct pair {
  struct key k[2];
  int n;
};

static void ranges(struct key *p, struct key *q)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && cerastes_owns_range(q, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2) && cerastes_owns_range(q, 2))
{
  (void)p;
  (void)q;
}

static void range_cell(struct key *p, struct key *q)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns_range(p, 2) && cerastes_owns(*q))
{
  (void)p;
  (void)q;
}

static void members(struct pair *s, struct pair *t)
    CERASTES_REQUIRES(cerastes_owns(s->k) && cerastes_owns(t->k))
    CERASTES_ENSURES(cerastes_owns(s->k) && cerastes_owns(t->k))
{
  (void)s;
  (void)t;
}

static void of_ranges(void)
{
  struct key x[2] = {{1, 2}, {3, 4}};
  struct key y[2] = {{5, 6}, {7, 8}};
  ranges(x, y);
}

static void of_range_cell(void)
{
  struct key x[2] = {{1, 2}, {3, 4}};
  struct key y[2] = {{5, 6}, {7, 8}};
  range_cell(x, &y[0]);
}

static void of_members(void)
{
  struct pair u = {{{1, 2}, {3, 4}}, 0};
  struct pair v = {{{5, 6}, {7, 8}}, 0};
  members(&u, &v);
}

int main(void)
{
  of_ranges();
  of_range_cell();
  of_members();
  return 0;
}
