// expect: error check @ L65
// expect: error check @ L81
// expect: error check @ L97
// expect: error check @ L113
// expect: error check @ L129
// expect: error check @ L150
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_loop_forgets.c
// Pins: the same programs with a read of the value after the loop: it is forgotten
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

struct shelf {
  struct item stock[2];
  int n;
};

static struct item g[2] = {{1, 2}, {3, 4}};

static void touch_range(struct item *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2))
{
  p[0].count = 1;
}

static void touch_elem(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(p[0]))
    CERASTES_ENSURES(cerastes_owns(p[0]))
{
  p[0].count = 1;
}

static void touch_stock(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns(s->stock))
    CERASTES_ENSURES(cerastes_owns(s->stock))
{
  s->stock[0].count = 1;
}

static void touch_global(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  g[0].count = 1;
}

static void of_local(void)
{
  struct item a[2] = {{1, 2}, {3, 4}};
  int before = a[0].id;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    touch_range(a);
    i++;
  }
  CERASTES_CHECK(a[0].id == before);  // <- here
  if (before == 0) { return; }
}

static void of_range(struct item *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2))
{
  int before = p[0].id;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    touch_range(p);
    i++;
  }
  CERASTES_CHECK(p[0].id == before);  // <- here
  if (before == 0) { return; }
}

static void of_elem(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(p[0]))
    CERASTES_ENSURES(cerastes_owns(p[0]))
{
  int before = p[0].id;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    touch_elem(p);
    i++;
  }
  CERASTES_CHECK(p[0].id == before);  // <- here
  if (before == 0) { return; }
}

static void of_member(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns(s->stock))
    CERASTES_ENSURES(cerastes_owns(s->stock))
{
  int before = s->stock[0].id;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    touch_stock(s);
    i++;
  }
  CERASTES_CHECK(s->stock[0].id == before);  // <- here
  if (before == 0) { return; }
}

static void of_global(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  int before = g[0].id;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    touch_global();
    i++;
  }
  CERASTES_CHECK(g[0].id == before);  // <- here
  if (before == 0) { return; }
}

static void of_inner(void)
{
  struct item a[2] = {{1, 2}, {3, 4}};
  int before = a[0].id;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2 && 0 <= i && i < 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      touch_range(a);
      j++;
    }
    i++;
  }
  CERASTES_CHECK(a[0].id == before);  // <- here
  if (before == 0) { return; }
}

int main(void)
{
  struct item a[2] = {{1, 2}, {3, 4}};
  struct shelf s = {{{1, 2}, {3, 4}}, 0};
  of_local();
  of_range(a);
  of_elem(a);
  of_member(&s);
  of_global();
  of_inner();
  return 0;
}
