// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 item 6 (a loop beside an instance that stays folded; the loop's own function neither folds nor unfolds, so the loop rule does not apply). Outcome 2 (a false alarm pinned for M4.5f2) would show as errors at the loop or at the closing brace
// Pre-registered from record 0069 item 6, before any run; a test with TWO ALLOWED OUTCOMES (the orchestrator decides after the first run): it verifies (the instance stays folded and is framed around the loop), or it is re-expected as a pin of a false alarm for M4.5f2 (the loop's heap places snapshot liveness for pointer locals: M4.5e2 session 5's pinned class) and moved to negative/ with its Pins line; written here as a positive
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

struct cell *create_cell(void)
    CERASTES_ENSURES(r, cell(r))
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 0;
  CERASTES_FOLD(cell(c));
  return c;
}

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}

void spin(struct cell *c, int n)
    CERASTES_REQUIRES(cell(c) && 0 <= n)
    CERASTES_ENSURES(cell(c))
{
  (void)c;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
}

int main(void)
{
  struct cell *c = create_cell();
  spin(c, 3);
  cell_dispose(c);
  return 0;
}
