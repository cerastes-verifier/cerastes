// expect: error leak @ L25
// mode: c23, c++20
// twin: tests/memory/ptr_step_owner_alias.c
// Pins: 0065 items 17 and 18 (the alias path, audit round B finding 3, question 483): an n-slot block stored through an `int **` alias into an owning MEMBER (`pp = &s.q`) reaches no value row at the store (as built after session 1), so each CONSUMER reports it, and this is the END OF SCOPE with the block still held: `leak` at the closing brace (the token row; the owner's own end-of-scope row is at the same line), one error
// Pre-registered from record 0065 items 17 and 18, before any run; one error at the marked line; UNSURE: whether the owner row and the token row print as two `leak` errors at the closing brace (they are two rows with two texts at one line; the expectation is ONE, as the merged rows of one atom print once); a test that VERIFIES is a STOP to report at once (an n-slot block hidden behind an alias in an owner)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

void member_leak(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return;
  }
  struct buf s = {NULL, 0};
  int **pp = &s.q;
  *pp = p;
}  // <- here
