// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the member-array atoms `cerastes_owns(s->stock)`, `cerastes_reads(s->stock)` and `cerastes_owns(gs.stock)` over elements with a `const` member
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

static struct shelf gs = {{{1, 2}, {3, 4}}, 0};

static void restock(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns(s->stock))
    CERASTES_ENSURES(cerastes_owns(s->stock) && s->stock[0].count == 5 && s->stock[0].id == cerastes_old(s->stock[0].id))
{
  s->stock[0].count = 5;
}

static int peek(const struct shelf *s)
    CERASTES_REQUIRES(cerastes_reads(s->stock))
    CERASTES_ENSURES(r, cerastes_reads(s->stock) && r == s->stock[1].id)
{
  return s->stock[1].id;
}

static void reset(void)
    CERASTES_REQUIRES(cerastes_owns(gs.stock))
    CERASTES_ENSURES(cerastes_owns(gs.stock) && gs.stock[0].count == 0)
{
  gs.stock[0].count = 0;
}

int main(void)
{
  struct shelf s = {{{1, 2}, {3, 4}}, 0};
  int r = peek(&s);
  (void)r;
  CERASTES_CHECK(r == 3 && s.stock[0].id == 1);
  restock(&s);
  CERASTES_CHECK(s.stock[0].count == 5 && s.stock[0].id == 1);
  reset();
  CERASTES_CHECK(gs.stock[0].count == 0);
  return gs.stock[0].count == 0 ? 0 : 1;
}
