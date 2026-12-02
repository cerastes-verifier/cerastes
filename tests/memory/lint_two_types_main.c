// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 item 17 (Part W, the type witness; question 405): two global arrays of structures of two element types in one unit, each with an array member at member index 1 and a different count (struct Q: 2 cells, struct R: 3 cells), read and written in main. Before Part W the unit's Viper is refused by the lint (no single table's run reads both program_start groups) although the program verifies; after it the Viper lints clean. The program is the control of negative/lint_two_types_main_check.c and negative/lint_two_types_main_index.c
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

int main(void)
{
  CERASTES_CHECK(gq[0].a[1] == 3 && gq[1].n == 4);
  CERASTES_CHECK(gr[0].a[2] == 0 && gr[2].n == 0);
  gq[1].a[0] = 50;
  gr[1].a[2] = 7;
  int i = 1;
  int j = 2;
  gr[i].a[j] = gr[1].a[2] + 1;
  CERASTES_CHECK(gq[1].a[0] == 50 && gq[0].a[0] == 2 && gr[1].a[2] == 8 && gr[0].a[2] == 0);
  int e = 2;
  gr[e].n = gq[0].n - 1;
  return gr[2].n;
}
