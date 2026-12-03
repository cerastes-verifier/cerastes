// expect: rejected cerastes-unsupported_annotation @ L14
// mode: c23, c++20
// twin: tests/memory/heap_block_then_load.c
// Pins: 0054 item 2, 0065 item 1 (staging pin; the home M4.8 is the test-mutator's reading of section 7 item 1, to confirm: owns_block of an element's value): owns_block(a[1].q) in a contract is rejected today ("a local or an element")
// Pre-registered from record 0065 item 1 (staged at Step 0 from R2's probe)
#include <cerastes.h>
#include <stdlib.h>

struct N {
  int *q;
};

int f(struct N *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 2) && cerastes_owns_block(a[1].q))  // <- here
{
  (void)a;
  return 0;
}
