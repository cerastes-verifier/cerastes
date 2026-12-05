// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 item 7 (a loop's back edge: the row stands when the body calls a function whose `ensures` holds an instance, `loop_may_allocate`; nothing is held at the back edge here)
// Pre-registered from record 0069 item 7, before any run; verifies in both modes: a loop whose body calls a function whose `ensures` holds an instance (so the back edge's second leak row stands, exemption `false`) and disposes it in the same iteration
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

void churn(int n)
    CERASTES_REQUIRES(0 <= n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    struct cell *c = create_cell();
    cell_dispose(c);
    i++;
  }
}

int main(void)
{
  churn(3);
  return 0;
}
