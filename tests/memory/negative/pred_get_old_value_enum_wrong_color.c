// expect: error postcondition @ L66
// mode: c23, c++20
// twin: tests/memory/pred_get_old_value_enum.c
// Pins: 0069 item 10 (an enumeration getter): `paint_next` writes BLUE where GREEN is claimed
// Pre-registered from record 0069 item 10, before any run; one error: `postcondition` at the closing brace
#include <cerastes.h>
#include <stdlib.h>

enum color {
  RED,
  GREEN,
  BLUE
};

struct paint {
  enum color c;
};

CERASTES_PREDICATE bool paint(struct paint *p)
{
  return cerastes_owns_block(p);
}

CERASTES_PURE enum color paint_color(struct paint *p)
    CERASTES_REQUIRES(paint(p))
{
  return cerastes_unfolding(paint(p), p->c);
}

struct paint *create_paint(enum color k)
    CERASTES_ENSURES(r, paint(r) && paint_color(r) == k)
{
  struct paint *p = (struct paint *)malloc(sizeof(struct paint));
  if (p == NULL) {
    abort();
  }
  p->c = k;
  CERASTES_FOLD(paint(p));
  return p;
}

enum color paint_get(struct paint *p)
    CERASTES_REQUIRES(paint(p))
    CERASTES_ENSURES(r, paint(p) && r == cerastes_old_value(paint_color(p)) && paint_color(p) == r)
{
  CERASTES_UNFOLD(paint(p));
  enum color k = p->c;
  CERASTES_FOLD(paint(p));
  return k;
}

void paint_dispose(struct paint *p)
    CERASTES_REQUIRES(paint(p))
{
  CERASTES_UNFOLD(paint(p));
  free(p);
}

void paint_next(struct paint *p)
    CERASTES_REQUIRES(paint(p) && paint_color(p) == RED)
    CERASTES_ENSURES(paint(p) && cerastes_old_value(paint_color(p)) == RED && paint_color(p) == GREEN)
{
  CERASTES_UNFOLD(paint(p));
  p->c = BLUE;
  CERASTES_FOLD(paint(p));
}  // <- here

int main(void)
{
  struct paint *p = create_paint(RED);
  paint_next(p);
  enum color k = paint_get(p);
  CERASTES_CHECK(k == GREEN);
  (void)k;
  paint_dispose(p);
  return 0;
}
