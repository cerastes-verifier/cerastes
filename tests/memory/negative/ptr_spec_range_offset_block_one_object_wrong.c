// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_block.c
// Pins: 0065 items 8 and 9 beside 0047 item 4 and the separation rows at calls (audit round C-b, finding F1, the caller whose block and range are ONE object): the callee takes `owns_block(b)` and `owns_range(p + k, n)` on two parameters and the caller passes the same one-int heap block as both with the offset 0 and the count 1 (`h(m, m, 0, 1)`): the range [0, 1) is inside the block, so ONLY "the block and the range are one object" can fail: the block's cell is needed twice (a fix that skipped the offset atoms at the block rows would verify this). The zero-offset row is owns_block_load_formal_and_load_same_block.c's (`f(a, &a)`: "the formal p and *pp name the same block: the block is needed twice", permission at the call)
// Pre-registered from record 0047 item 4 ("two block sites, or a block site and an `owns`/`reads`/`live` site, never name one block") and that precedent, before any run (the audited build exits 3 on `h`'s clauses, a fix is being built): permission at the call. UNSURE: the category and the line (the precedent is `permission` at the call; here the second resource is a range atom at a symbolic offset that is 0 at the call, so the separation row is the one of a range atom against a block site), and one error or more at the call
#include <cerastes.h>
#include <stdlib.h>

void h(int *b, int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_owns_range(p + k, n) && 0 <= k && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_block(b) && cerastes_owns_range(p + k, n))
{
  (void)n;
  p[k] = 0;
}

void one_object(void)
{
  int *m = (int *)malloc(sizeof(int));
  if (m == NULL) {
    abort();
  }
  *m = 0;
  h(m, m, 0, 1);  // <- here
  free(m);
}
