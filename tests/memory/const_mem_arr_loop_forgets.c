// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop whose call takes the half without restating the leaf, for each carrier (a local array, an `owns_range` parameter, an element atom, a member-array atom, a global's whole-array atom, an inner loop): the program without a read of the value verifies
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
