// expect: rejected cerastes-unsupported_statement @ L34
// mode: c23, c++20
// twin: tests/memory/pred_loop_fold_no_instance.c
// Pins: 0070 item 11 (a loop owner: an owner in memory, 0055): the struct local `s` holds the owning field `s.data`, which the loop body writes through (`*s.data = i`); a predicate loop that would carry it through the loop's own owner carriers is `unsupported_statement` at the loop (the VIR contract, section (d): an owner in memory is refused through the loop's own carriers)
// Pre-registered from record 0070 item 11, before any run; one rejection: `unsupported_statement` at the `while` line
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int f(int k)
    CERASTES_REQUIRES(0 <= k)
{
  struct buf s = { NULL, 0 };
  s.data = (int *)malloc(sizeof(int));
  if (s.data == NULL) {
    return 1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {  // <- here
    struct cell *c = (struct cell *)malloc(sizeof(struct cell));
    if (c == NULL) {
      abort();
    }
    c->x = i;
    *s.data = i;
    CERASTES_FOLD(cell(c));
    CERASTES_UNFOLD(cell(c));
    free(c);
    i++;
  }
  free(s.data);
  return 0;
}
