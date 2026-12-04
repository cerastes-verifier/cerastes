// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 7 to 9 (audit round C-b, finding F2: the five ties and keys of the well-formedness method that an offset base touches): the positive twins of ptr_spec_wf_ties_wrong.c, each the wrong function with the one thing that made it wrong replaced by what holds: `ok_m7` (a read of `p[1].x` over `reads_range(p + 1, n)` of structures while `q->x` is written: the cell below the range is another object's, the cell inside it is the range's), `ok_r3` (`*(p + 1)` under a `forall` over `p[0..n)` and a second range below), `ok_r5` (one key, `*(p - 1)`, used three times: the sign class of the key), `ok_r4` (`cerastes_old(*(p + 1)) + 1`: the old value's ghost is not the post value's)
// Pre-registered from the auditor's round C-b probes (A/p/c3_m7.c, c3_r3.c, c3_r5.c: `ok_m7`, `ok_r3`, `ok_r5` and `ok_r4` verify on the audited build in both modes), before any run in this tree. Not `ok_m6`: the auditor's own postcondition there is wrong (`p[1] + 1 > -2147483647` has no lower bound for p[1]), so its twin would not verify; ptr_spec_wf_ties_wrong.c's `w_m6` still stands for the tie of `wf_method` #3. UNSURE: nothing about the verdicts
#include <cerastes.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool lt100(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] < 100;
}

int ok_m7(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && cerastes_owns(*q) && q == p && 1 <= n && n <= 100 && p[1].x < 100 && p[1].x > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && cerastes_owns(*q) && p[1].x + 1 > 1)
{
  (void)p;
  (void)n;
  q->x = 2147483647;
  return 0;
}

int ok_r3(const int *p, const int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(q, 1) && p == q + 1 && cerastes_reads_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(lt100, p, n) && *(p + 1) + 1 > -2147483647)
    CERASTES_ENSURES(x, cerastes_reads_range(q, 1) && cerastes_reads_range(p, n))
{
  (void)p;
  (void)q;
  (void)n;
  return 0;
}

int ok_r5(const int *p, const int *r, int n)
    CERASTES_REQUIRES(cerastes_reads_range(r, n) && 6 <= n && n <= 100 && p == r + 2 && *(p - 1) < 100 && *(p - 1) > 0 && *(p - 1) + 1 > 1)
    CERASTES_ENSURES(x, cerastes_reads_range(r, n))
{
  (void)p;
  (void)r;
  (void)n;
  return 0;
}

int ok_r4(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && *(p + 1) < 100 && *(p + 1) > 0)
    CERASTES_ENSURES(x, cerastes_owns_range(p, n) && cerastes_old(*(p + 1)) + 1 > 1)
{
  (void)n;
  p[1] = 2147483647;
  return 0;
}
