// expect: error permission @ L15
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_block.c
// Pins: 0065 items 8 and 9 beside 0047 item 6 (audit round C-b, finding F1, the callee that frees the block it promises back): `fr_back` frees `b` and still promises `owns_block(b)` and the range at the offset; the row is the zero-offset form's (owning_beside_block_free.c: "the callee frees the block the merged site promises back: permission at the closing brace"; heap_loop_param_block_freed.c is the same for a plain `owns_block(a)` in both lists), and the range at the offset must not change it
// Pre-registered from record 0047 item 6 and 0052 item 6c (their zero-offset twins), and record 0065 items 8 and 9, before any run (the audited build exits 3 on the clauses, a fix is being built): one permission at the closing brace of `fr_back`. UNSURE: one error or two at the brace (the block's token row and the liveness row: heap_free_borrowed.c's header says the same of the token and liveness rows, and the zero-offset twins print one); the line of the range's own return row, which is satisfied here (`p[1] = 0` keeps it)
#include <cerastes.h>
#include <stdlib.h>

void fr_back(int *b, int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_owns_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_block(b) && cerastes_owns_range(p + 1, n))
{
  free(b);
  p[1] = 0;
}  // <- here
