// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a guard that is false at the loop's entry: the atom's amount is taken there all the same, and a later iteration holds it and at least the const share (a `const` member and a `const` array member)
// From record 0078 item 10, "A loop's written atom (Part W)" (S15 session 7)
#include <cerastes.h>
#include <stddef.h>

struct one {
  const int x;
};

struct rec {
  const int tag[2];
};

static void of_member(struct one *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q))
{
  struct one *c = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && c == q && (i == 0 || cerastes_owns(*c)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (c != NULL) {
      i++;
    }
  }
}

static void of_array(struct rec *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q))
{
  struct rec *c = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && c == q && (i == 0 || cerastes_owns(*c)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (c != NULL) {
      i++;
    }
  }
}

int main(void)
{
  struct one a = {1};
  struct rec b = {{2, 3}};
  of_member(&a);
  of_array(&b);
  return 0;
}
