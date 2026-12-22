// expect: error leak @ L28
// mode: c23, c++20
// twin: tests/memory/heap_loop_null_root_param.c
// Pins: 0065 item 19b (S11 Part B: the guard of a token place says `O != null ==> block_of(A) != block_of(O)` for another root O; `block_of(null)` is unconstrained): a root that may be null AFTER a root that is not: each iteration allocates a block and drops it, `leak` at the loop body's closing brace, and nothing about the places of the null root
// Pre-registered by S11 session 1's mutation triage (test-mutator-c), before any run of this file
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };

void f(struct acc *a, struct acc *b, int n)
    CERASTES_REQUIRES(cerastes_owns_block(a) && (b == NULL || cerastes_owns_block(b)) && 0 <= n && n <= 100)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    a->bal = i;
    if (b != NULL) {
      b->bal = i;
    }
    struct acc *t = (struct acc *)calloc(1, sizeof(struct acc));
    if (t != NULL) {
      t->bal = i;
    }
    i++;
  }  // <- here
  free(a);
  free(b);
}
