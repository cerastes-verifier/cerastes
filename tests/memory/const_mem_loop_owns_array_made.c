// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `const` array member of an object that no automatic place holds (a result of a function without a body), so that the atom's own rows decide: the value of an element is kept, two atoms over two objects, and the pointer moved onto a local; a `const` scalar member of such an object keeps its value too
// From record 0078 item 10, "A loop's written atom (Part W)" (S15 session 7, audit)
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int tag[2];
  long n;
};

// Another unit defines it.
struct rec *make(void)
    CERASTES_ENSURES(r, cerastes_owns(*r));

struct item {
  const int id;
  long count;
};

// Another unit defines it.
struct item *make_item(void)
    CERASTES_ENSURES(r, cerastes_owns(*r));

int scalar(int n)
    CERASTES_REQUIRES(0 <= n && n <= 9)
{
  struct item *c = make_item();
  int t = c->id;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c->count = i;
    i++;
  }
  CERASTES_CHECK(c->id == t);
  return t;
}

int kept(int n)
    CERASTES_REQUIRES(0 <= n && n <= 9)
{
  struct rec *c = make();
  int t = c->tag[1];
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c->n = i;
    i++;
  }
  CERASTES_CHECK(c->tag[1] == t);
  return t;
}

void two(int n)
    CERASTES_REQUIRES(0 <= n && n <= 9)
{
  struct rec *c = make();
  struct rec *d = make();
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && cerastes_owns(*d) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c->n = i;
    i++;
  }
  d->n = 2;
}

void to_local(int n)
    CERASTES_REQUIRES(0 <= n && n <= 9)
{
  struct rec *c = make();
  struct rec a = {{1, 2}, 3};
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c = &a;
    c->n = i;
    i++;
  }
}
