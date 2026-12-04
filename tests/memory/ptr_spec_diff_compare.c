// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 7, "Its overflow row" (questions 522 and 528): a pointer difference that is the DIRECT operand of a comparison with a signed operand of its type or a wider one (`q - p == k`, `q - p <= n`, `int k` and `n`) draws the one-object row only, so under `live` atoms alone and the ordering `p <= q` (which gives the one-object fact) the requires is well formed and the function verifies: nothing bounds a block's length, and the comparison reads the exact difference of the two offsets
// Pre-registered from record 0065 item 7 as amended by the orchestrator's correction to question 522 (session 3, after the audit), before any run: verifies. UNSURE: whether `int` counts as 'a signed integer of the difference's type or a wider one' (the correction's own example is `q - p == k` with an int `k`; if the first run reports overflow at the requires, the row is wrong, not the program: ask)
#include <cerastes.h>

int relate(int *p, int *q, int k)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && q - p == k)
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && r == k)
{
  (void)p;
  (void)q;
  return k;
}

int relate_le(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && q - p <= n)
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && r == n)
{
  (void)p;
  (void)q;
  return n;
}
