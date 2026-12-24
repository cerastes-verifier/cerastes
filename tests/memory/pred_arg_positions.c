// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 20: in an initializer, an assignment, a returned value and a loop body the argument's local is declared before the statement
// Pre-registered from record 0076 item 20 before Part A's code (session 6); an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int cell_val(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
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

void cell_set(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c) && -1000 <= v && v <= 1000)
    CERASTES_ENSURES(cell(c) && cell_val(c) == v)
{
  CERASTES_UNFOLD(cell(c));
  c->x = v;
  CERASTES_FOLD(cell(c));
}

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}

int cell_take(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c) && -1000 <= v && v <= 1000)
    CERASTES_ENSURES(r, cell(c) && cell_val(c) == v && r == v)
{
  cell_set(c, v);
  return v;
}

int below(struct cell *c, int k)
    CERASTES_REQUIRES(cell(c) && 0 < k && k <= 100)
    CERASTES_ENSURES(r, cell(c) && r == k - 1)
{
  return cell_take(c, k - 1);
}

void positions(struct cell *c, int n)
    CERASTES_REQUIRES(cell(c) && 0 <= n && n <= 100)
    CERASTES_ENSURES(cell(c))
{
  [[maybe_unused]] int r = cell_take(c, n + 1);
  CERASTES_CHECK(r == n + 1);
  r = cell_take(c, -n);
  CERASTES_CHECK(r == -n);
  int i = 0;
  CERASTES_INVARIANT(cell(c) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    cell_set(c, i - 1);
    CERASTES_CHECK(cell_val(c) == i - 1);
    i++;
  }
}

int main(void)
{
  struct cell *c = create_cell();
  positions(c, 3);
  int b = below(c, 4);
  CERASTES_CHECK(b == 3);
  cell_dispose(c);
  return b < 0;
}
