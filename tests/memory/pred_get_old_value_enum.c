// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 item 10 and P87 (c) (an enumeration getter: C++20 passes the argument under an implicit cast to `int`, C23 as itself): `cerastes_old_value(paint_color(p)) == RED` and the getter in `requires` and `ensures`
// Pre-registered from record 0069 item 10 and P87 (c), before any run; verifies in both modes (UNSURE: an enumeration result of a `pure` function and an enumeration member under a block atom are admitted; a rejection there is a finding to report, not a flip)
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
  p->c = GREEN;
  CERASTES_FOLD(paint(p));
}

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
