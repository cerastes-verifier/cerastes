// expect: rejected cerastes-unsupported_annotation @ L20
// expect: rejected cerastes-unsupported_annotation @ L34
// mode: c23, c++20
// twin: tests/memory/owning_field_loop_local_written.c
// Pins: 0054 item 4, 0065 item 18 (staging pin; stays rejected, no session named): owns_block of the address of a local object, a local array's decay and &s.q of a local structure's member, is never the start of an allocation: rejected in a loop invariant today ("a local or an element"); owns_block of a plain local pointer variable verifies
// Pre-registered from record 0065 item 1 (staged at Step 0 from R2's probe r2_owns_block_local_object.c)
#include <cerastes.h>
#include <stdlib.h>

struct N {
  int *q;
};

int local_array(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
{
  int a[2] = {0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(cerastes_owns_block(a))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i += 1;
  }
  return a[0];
}

int local_member(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
{
  struct N s = {NULL};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(cerastes_owns_block(&s.q))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i += 1;
  }
  return s.q == NULL ? 0 : 1;
}
