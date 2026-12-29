// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a member array in a local, a by-value parameter's copy, a global and behind `reads(*s)` and `owns(*s)`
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

static int first_id(const struct shelf *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(r, cerastes_reads(*s) && r == s->stock[0].id)
{
  return s->stock[0].id;
}

static void set_count(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s) && s->stock[1].count == 9 && s->stock[1].id == cerastes_old(s->stock[1].id))
    CERASTES_ENSURES(s->stock[0].id == cerastes_old(s->stock[0].id) && s->stock[0].count == cerastes_old(s->stock[0].count) && s->n == cerastes_old(s->n))
{
  s->stock[1].count = 9;
}

static int by_value(struct shelf c)
    CERASTES_REQUIRES(c.n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  c.stock[0].count = 1;
  return c.n;
}

int main(void)
{
  struct shelf s = {{{5, 6}, {7, 8}}, 1};
  set_count(&s);
  int a = first_id(&s);
  int b = by_value(s);
  int c = first_id(&gs);
  CERASTES_CHECK(a == 5 && b == 1 && c == 1 && s.stock[1].count == 9 && s.stock[1].id == 7 && s.stock[0].count == 6);
  return (a == 5 && b == 1 && c == 1) ? 0 : 1;
}
