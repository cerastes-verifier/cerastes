// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 2314 with S15's form (a `const` member): the guard reads a range that the function holds, `a[0] == 1`, so the atom is on and the object is held
// Pre-registered (M4.8) for the joined tree, before its first run there
#include <cerastes.h>
#include <stddef.h>

struct one {
  const int x;
};

void of_member(struct one *r, const int *a)
    CERASTES_REQUIRES(cerastes_owns(*r) && cerastes_reads_range(a, 2) && a[0] == 1)
    CERASTES_ENSURES(cerastes_owns(*r) && cerastes_reads_range(a, 2))
{
  (void)a;
  struct one *c = r;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && c == r)
  CERASTES_INVARIANT(a[0] == 0 || cerastes_owns(*c))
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
  int g[2] = {1, 0};
  of_member(&a, g);
  return 0;
}
