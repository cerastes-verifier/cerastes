// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop writes `count` in the places of an `owns_range` parameter, of a local's member array and of a pointee, and every `id` is kept
// Record 0078 item 10 (clarified in session 6)
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

struct shelf {
  int n;
  struct item stock[2];
};

static void range_loop(struct item *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2))
{
  int before = p[1].id;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    p[i].count = i;
    i++;
  }
  CERASTES_CHECK(p[1].id == before);
  if (before < 0) { return; }
}

static int member_loop(void)
    CERASTES_ENSURES(r, r == 4)
{
  struct shelf s = {2, {{1, 2}, {3, 4}}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    s.stock[i].count = i;
    i++;
  }
  CERASTES_CHECK(s.stock[0].id == 1 && s.stock[1].id == 3);
  return s.stock[0].id + s.stock[1].id;
}

static void pointee_loop(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  int before = s->stock[1].id;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    s->stock[i].count = i;
    i++;
  }
  CERASTES_CHECK(s->stock[1].id == before);
  if (before < 0) { return; }
}

int main(void)
{
  struct item a[2] = {{1, 2}, {3, 4}};
  struct shelf s = {2, {{1, 2}, {3, 4}}};
  range_loop(a);
  int ids = member_loop();
  pointee_loop(&s);
  return ids == 4 ? 0 : 1;
}
