// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 20: comparisons, logical and conditional operators (with their guards) and integer casts as arguments beside an instance, `bool`, enumeration and character values and the conversion of a pointer to `bool` among them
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

struct pos {
  int v;
};

enum color {
  RED,
  GREEN
};

void cell_flag(struct cell *c, bool b)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c) && cell_val(c) == (b ? 1 : 0))
{
  CERASTES_UNFOLD(cell(c));
  c->x = b ? 1 : 0;
  CERASTES_FOLD(cell(c));
}

void operators(struct cell *c, int k)
    CERASTES_REQUIRES(cell(c) && -100 <= k && k <= 100)
    CERASTES_ENSURES(cell(c))
{
  cell_flag(c, k > 0);
  CERASTES_CHECK(cell_val(c) == (k > 0 ? 1 : 0));
  cell_flag(c, !(k == 3) || k < -50);
  CERASTES_CHECK(cell_val(c) == (k == 3 ? 0 : 1));
  cell_set(c, k > 0 ? k : -k);
  CERASTES_CHECK(cell_val(c) >= 0);
  cell_set(c, (signed char)k);
  CERASTES_CHECK(cell_val(c) == k);
}

void guarded(struct cell *c, int k)
    CERASTES_REQUIRES(cell(c) && -100 <= k)
    CERASTES_ENSURES(cell(c))
{
  cell_set(c, k < 100 ? k + 1 : 0);
  CERASTES_CHECK(cell_val(c) <= 100);
}

int main(void)
{
  struct cell *c = create_cell();
  operators(c, 5);
  guarded(c, 5);
  struct pos *p = NULL;
  cell_flag(c, p != NULL && p->v > 0);
  CERASTES_CHECK(cell_val(c) == 0);
  cell_flag(c, p);
  CERASTES_CHECK(cell_val(c) == 0);
  cell_flag(c, !p);
  CERASTES_CHECK(cell_val(c) == 1);
  enum color e = GREEN;
  cell_set(c, (int)e);
  CERASTES_CHECK(cell_val(c) == 1);
  char ch = 'a';
  cell_set(c, (int)ch);
  CERASTES_CHECK(cell_val(c) == 'a');
  cell_dispose(c);
  return 0;
}
