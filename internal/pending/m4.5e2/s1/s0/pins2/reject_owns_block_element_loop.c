// expect: rejected cerastes-unsupported_annotation @ L14
// mode: c23, c++20
// twin: tests/memory/owning_field_loop_local_written.c
// Pins: 0054 item 4, 0065 item 1 (staging pin; the home M4.8 is the test-mutator's reading of section 7 item 1, to confirm): owns_block(a[1]) of an element of an array of pointers in a loop invariant is rejected today ("a local or an element"; owns_block of a plain local pointer variable verifies)
// Pre-registered from record 0065 item 1 (staged at Step 0 from R2's probe)
#include <cerastes.h>
#include <stdlib.h>

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
{
  int *a[2] = {NULL, NULL};
  int i = 0;
  CERASTES_INVARIANT(a[1] == NULL || cerastes_owns_block(a[1]))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i += 1;
  }
  return a[0] == NULL ? 0 : 1;
}
