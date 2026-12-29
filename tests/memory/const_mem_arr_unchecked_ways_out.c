// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 1552 (a)'s ways out: `reads_range` and the member-array `reads` without a body, and `owns_range` with one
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

// Another unit defines them.
int first_of(const struct shelf *s)
    CERASTES_REQUIRES(cerastes_reads(s->stock))
    CERASTES_ENSURES(r, cerastes_reads(s->stock) && r == s->stock[0].id);
int total(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && r == p[0].id);
static void with_body(struct item *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && p[0].count < 100)
    CERASTES_ENSURES(cerastes_owns_range(p, 2) && p[0].id == cerastes_old(p[0].id))
{
  p[0].count++;
}

int main(void)
{
  struct item a[2] = {{1, 2}, {3, 4}};
  with_body(a);
  int r = total(a);
  (void)r;
  CERASTES_CHECK(r == 1 && a[0].id == 1);
  struct shelf s = {{{7, 0}, {8, 0}}, 0};
  int q = first_of(&s);
  (void)q;
  CERASTES_CHECK(q == 7 && s.stock[1].id == 8);
  return (a[0].id == 1) ? 0 : 1;
}
