// expect: error pointer-comparison @ L10
// mode: c23, c++20
// twin: tests/memory/ptr_spec_result_order.c
// Pins: 0065 item 7: (the twin of advance_ordered in the positive, with p <= r dropped and the result replaced by a parameter q, so that the caller holds no result pointer of unknown object) q - p without p <= q (or any statement that puts q and p in one object) before it: the one-object row of the difference fails at the ensures clause (a bodiless declaration, so no body's own rows); that row is the difference's ONLY row in an annotation (question 522: no overflow row)
// Pre-registered from record 0065 item 7 (Part C), before any run, REPAIRED after the first end-to-end probe (edg-backend report 4: the result form printed overflow at L10, which question 522 removed, and lifetime at the caller's L15, the program's own flaw: the call's result pointer has no live or block fact without the ordering): exactly one error, pointer-comparison at the contract. UNSURE: the line (the clause, by 0037 item 7's rule for a contract) and that the caller draws no error of its own now (the call passes a to both p and q and takes no pointer back)
#include <cerastes.h>

void diff_unordered(int *p, int n, int *q, int k)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= k && k <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && q - p == k);  // <- here

void use(void)
{
  int a[3] = {1, 2, 3};
  diff_unordered(a, 3, a, 0);
}
