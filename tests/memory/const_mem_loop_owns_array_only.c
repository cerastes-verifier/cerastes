// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a local whose structure has only an array member, `const` or not, under a loop clause `owns(*c)` with `c` moving between two such locals: the atom states no liveness of its own, the array places carry it (both ended in the internal check before)
// From record 0078 item 10, "A loop's written atom (Part W)", the sentence on structures with array members only (S15 session 7)
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int tag[2];
};

struct plain {
  int tag[2];
};

static int of_const(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct rec a = {{1, 2}};
  struct rec b = {{3, 4}};
  struct rec *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && (c == &a || c == &b) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c = &b;
    i++;
  }
  CERASTES_CHECK(c == &a || c == &b);
  CERASTES_CHECK(a.tag[1] == 2);
  CERASTES_CHECK(b.tag[1] == 4);
  return c->tag[0];
}

static int of_plain(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct plain a = {{1, 2}};
  struct plain b = {{3, 4}};
  struct plain *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && (c == &a || c == &b) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c = &b;
    i++;
  }
  CERASTES_CHECK(c == &a || c == &b);
  CERASTES_CHECK(a.tag[1] == 2);
  CERASTES_CHECK(b.tag[1] == 4);
  return c->tag[0];
}

int main(void)
{
  int x = of_const(3);
  int y = of_plain(3);
  return (x > 0 && y > 0) ? 0 : 1;
}
