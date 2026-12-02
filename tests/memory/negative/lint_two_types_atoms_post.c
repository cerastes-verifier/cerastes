// expect: error postcondition @ L41
// mode: c23, c++20
// twin: tests/memory/lint_two_types_atoms.c
// Pins: 0064 item 17 (Part W): lint_two_types_atoms.c with gr[0].n == 0 dropped from bump_both's requires (the one edit; the ensures still claims it): owns(gr) lets the body change gr[0].n, and nothing in the requires ties it, so the strengthened postcondition may not hold: postcondition at the closing brace of bump_both. The caller's call and checks are unaffected (main holds gr[0].n == 0 from program_start)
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
    CERASTES_REQUIRES(cerastes_owns(gq) && cerastes_owns(gr) && gq[1].a[0] == 5 && gr[2].a[2] == 0)
    CERASTES_ENSURES(cerastes_owns(gq) && cerastes_owns(gr) && gq[1].a[0] == 6 && gr[2].a[2] == 1 && gr[0].n == 0)
{
  gq[1].a[0] += 1;
  gr[2].a[2] += 1;
}  // <- here

int main(void)
{
  int p = peek_q();
  int q = peek_r();
  CERASTES_CHECK(p == 3 && q == 0);
  bump_both();
  CERASTES_CHECK(gq[1].a[0] == 6 && gr[2].a[2] == 1 && gr[0].n == 0);
  return (p - 3) + q;
}
