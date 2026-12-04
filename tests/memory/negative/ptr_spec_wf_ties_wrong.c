// expect: error overflow @ L24
// expect: error overflow @ L34
// expect: error overflow @ L43
// expect: error overflow @ L53
// expect: error overflow @ L64
// mode: c23, c++20
// twin: tests/memory/ptr_spec_wf_ties.c
// Pins: 0065 items 7 to 9 (audit round C-b, finding F2: five mutations of the well-formedness method that the session called "needle only / unobserved" each make one of these verify; the unmutated code reports each, in both modes): `w_m6` (a `reads_range(p + 1, n)` tie that must not cover `p[0]`, which is `*q`, the cell below the range: the body writes INT_MAX into it, so the ensures' `p[0] + 1` overflows), `w_m7` (the same over structures: `p[0].x` is `q->x`), `w_r3` (`*(p - 1)` in a requires beside a `forall` over `p[0..n)`: the cell below is not under the quantifier, so its `+ 1` may overflow), `w_r5` (`*(p - 1)` and `*(p + 1)` are two keys: the bound on the first says nothing of the second), `w_r4` (the old and the post value of `*(p + 1)` are two ghosts: the body writes INT_MAX)
// Pre-registered from the auditor's probes c3_m6.c (L5), c3_m7.c (L6), c3_r3.c (L5) and c3_r5.c (L4, L13) of round C-b, their rows read from the audited build's output (an `overflow` at the line of the clause that holds the sum), before any run in this tree; the layout of each function is the probe's, so the row is at the line of its REQUIRES (w_r3, w_r5) or its ENSURES (w_m6, w_m7, w_r4). The five wrong functions are independent: one row each. UNSURE: one error or two per function (the audit saw one each); the five mutants were text mutants of the emitted Viper, so a mutant BUILD that drops an offset would remove one row here
#include <cerastes.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool lt100(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] < 100;
}

int w_m6(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && cerastes_owns(*q) && q == p && 1 <= n && n <= 100 && p[0] < 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && cerastes_owns(*q) && p[0] + 1 > -2147483647)  // <- here
{
  (void)p;
  (void)n;
  *q = 2147483647;
  return 0;
}

int w_m7(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && cerastes_owns(*q) && q == p && 1 <= n && n <= 100 && p[0].x < 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && cerastes_owns(*q) && p[0].x + 1 > -2147483647)  // <- here
{
  (void)p;
  (void)n;
  q->x = 2147483647;
  return 0;
}

int w_r3(const int *p, const int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(q, 1) && p == q + 1 && cerastes_reads_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(lt100, p, n) && *(p - 1) + 1 > -2147483647)  // <- here
    CERASTES_ENSURES(x, cerastes_reads_range(q, 1) && cerastes_reads_range(p, n))
{
  (void)p;
  (void)q;
  (void)n;
  return 0;
}

int w_r5(const int *p, const int *r, int n)
    CERASTES_REQUIRES(cerastes_reads_range(r, n) && 6 <= n && n <= 100 && p == r + 2 && *(p - 1) < 100 && *(p + 1) + 1 > -2147483647)  // <- here
    CERASTES_ENSURES(x, cerastes_reads_range(r, n))
{
  (void)p;
  (void)r;
  (void)n;
  return 0;
}

int w_r4(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && *(p + 1) < 100)
    CERASTES_ENSURES(x, cerastes_owns_range(p, n) && *(p + 1) + 1 > -2147483647)  // <- here
{
  (void)n;
  p[1] = 2147483647;
  return 0;
}
