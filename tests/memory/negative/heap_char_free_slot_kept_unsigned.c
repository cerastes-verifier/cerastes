// expect: error invalid-free @ L26
// expect: error invalid-free @ L26
// mode: c23, c++20
// twin: tests/memory/heap_char_borrow_range.c
// Pins: 0075 item 16 (b) with 0065 item 17, trap T1 (heap_array_free_slot_kept.c for characters; the mutation lane's survivors, the marked range rows of the whole-block `free` of an `n * sizeof(unsigned char)` `unsigned char` block (the `uchar` rows) had no twin): a callee WITH a body that requires `owns(*q)` of one slot and ensures only `live(q)` keeps the slot, so the `free` of the whole block that follows does not own slot `k`: two `invalid-free` errors at the `free`, one per row: the liveness row (`frees p while a pointer to it may still be in use elsewhere`) and the marked range row (`frees p without owning all of it`)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; two `invalid-free` errors at the marked line, as heap_array_free_slot_kept.c (its probe reported the same two for `int`); UNSURE: the C++ run (that test's own UNSURE) and a third error (the leak-free exit of the failed `free`)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void keep(unsigned char *q CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_live(q))
{
}

int f(int n, int k)
    CERASTES_REQUIRES(2 <= n && n <= 100 && 0 <= k && k < n)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  unsigned char *p = (unsigned char *)malloc(n * sizeof(unsigned char));
  if (p == NULL) {
    return -1;
  }
  keep(&p[k]);
  free(p);  // <- here
  return 0;
}
