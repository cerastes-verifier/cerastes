// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `const` array member of scalars under a loop clause `owns(*c)`: a local and a parameter; the elements are read and known
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
// `n` is `long`: a loop that writes the element type of the member array forgets its values (changed after the first run)
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int tag[2];
  long n;
};

static void of_param(struct rec *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns(*p) && p->tag[0] == cerastes_old(p->tag[0]) && p->tag[1] == cerastes_old(p->tag[1]))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p->n = p->tag[1];
    i++;
  }
}

int main(void)
{
  struct rec a = {{5, 6}, 0};
  struct rec *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    c->n = c->tag[1];
    i++;
  }
  CERASTES_CHECK(a.tag[1] == 6);
  of_param(&a, 3);
  CERASTES_CHECK(a.tag[0] == 5 && a.tag[1] == 6);
  return (a.tag[1] == 6) ? 0 : 1;
}
