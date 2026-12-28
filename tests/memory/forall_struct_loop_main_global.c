// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 4 (F1b): the ARRAY PLACE of `main`'s global array of structures (not a range atom of a contract: `main` has none): a member read under the binder in a loop invariant is framed by it, in a loop that writes the array and in one that only calls a function that reads it; the `check` after both loops reads through `main`'s own permission
// Pre-registered from record 0082 item 4 and question 1981, after the Audit B probe auditor-b/p/g1_main_global_ok.c: verifies
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_is_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == 0;
}

struct P ga[2];

void look(void)
    CERASTES_REQUIRES(cerastes_reads(ga))
    CERASTES_ENSURES(cerastes_reads(ga))
{
}

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_is_zero, ga, i))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    ga[i].x = 0;
    i = i + 1;
  }
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= 2 && cerastes_forall(x_is_zero, ga, 2))
  CERASTES_DECREASES(2 - j)
  while (j < 2) {
    ga[j].y = 1;
    look();
    j = j + 1;
  }
  CERASTES_CHECK(cerastes_forall(x_is_zero, ga, 2));
  return ga[1].x;
}
