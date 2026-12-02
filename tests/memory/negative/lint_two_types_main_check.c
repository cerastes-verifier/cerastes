// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/lint_two_types_main.c
// Pins: 0064 item 17 (Part W): lint_two_types_main.c with the value of the write through the variable indexes claimed one too high: gr[1].a[2] is 8 after gr[i].a[j] = gr[1].a[2] + 1 (the one edit: 8 in the positive, 9 here), so the check fails and nothing else does
// Pre-registered from record 0064 item 17 (Part W), before any run: the one error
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
  CERASTES_CHECK(gq[1].a[0] == 50 && gq[0].a[0] == 2 && gr[1].a[2] == 9 && gr[0].a[2] == 0);  // <- here
  int e = 2;
  gr[e].n = gq[0].n - 1;
  return gr[2].n;
}
