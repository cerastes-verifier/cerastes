// expect: error permission @ L48
// expect: error permission @ L54
// expect: error permission @ L60
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_two.c
// Pins: the same calls with one object named twice: the second share is not held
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
  ranges(x, x);  // <- here
}

static void of_range_cell(void)
{
  struct key x[2] = {{1, 2}, {3, 4}};
  range_cell(x, &x[1]);  // <- here
}

static void of_members(void)
{
  struct pair u = {{{1, 2}, {3, 4}}, 0};
  members(&u, &u);  // <- here
}

int main(void)
{
  of_ranges();
  of_range_cell();
  of_members();
  return 0;
}
