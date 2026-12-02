// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 item 17 (Part W, the type witness; question 405): two global arrays of structures of two element types in one unit (struct Q with an array member of 2 cells, struct R with one of 3, both at member index 1), each under its own atom: reads(gq) and reads(gr) in two callees, owns(gq) with owns(gr) in a third (a leaf read in each requires and ensures), all called from main. Before Part W the Viper of the unit is refused by the lint although the program verifies; after it the Viper lints clean. The program is the control of negative/lint_two_types_atoms_post.c and negative/lint_two_types_atoms_call.c. Two atoms over two different global arrays in one contract has no precedent in the tree: the first run may show a shape the model does not take, and then the program is changed, not an expectation
// Pre-registered from record 0064 item 17 (Part W), before any run: verifies
#include <cerastes.h>

struct Q {
  int n;
  int a[2];
};

struct R {
  int n;
  int a[3];
};

static struct Q gq[2] = {{1, {2, 3}}, {4, {5, 6}}};
static struct R gr[3];

int peek_q(void)
    CERASTES_REQUIRES(cerastes_reads(gq) && gq[0].a[1] == 3)
    CERASTES_ENSURES(r, cerastes_reads(gq) && r == 3)
{
  return gq[0].a[1];
}

int peek_r(void)
    CERASTES_REQUIRES(cerastes_reads(gr) && gr[2].a[2] == 0)
    CERASTES_ENSURES(r, cerastes_reads(gr) && r == 0)
{
  return gr[2].a[2];
}

void bump_both(void)
    CERASTES_REQUIRES(cerastes_owns(gq) && cerastes_owns(gr) && gq[1].a[0] == 5 && gr[2].a[2] == 0 && gr[0].n == 0)
    CERASTES_ENSURES(cerastes_owns(gq) && cerastes_owns(gr) && gq[1].a[0] == 6 && gr[2].a[2] == 1 && gr[0].n == 0)
{
  gq[1].a[0] += 1;
  gr[2].a[2] += 1;
}

int main(void)
{
  int p = peek_q();
  int q = peek_r();
  CERASTES_CHECK(p == 3 && q == 0);
  bump_both();
  CERASTES_CHECK(gq[1].a[0] == 6 && gr[2].a[2] == 1 && gr[0].n == 0);
  return (p - 3) + q;
}
