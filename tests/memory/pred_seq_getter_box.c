// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 8 (a getter without recursion): `pair_values(p)` = `cerastes_unfolding(pair_p(p), cerastes_seq_of(int, p->x, p->y))` over a non-recursive predicate, its measure its instance (implied), the implied `ensures` `sq_in` from the cell facts, a constructor that states the value (`== cerastes_seq_of(int, x, y)`), checks of the length and an element with their `_at` row
// Pre-registered from record 0074 (Part B), before any run: verifies in both modes (the getter's body is one `unfolding` of a record, as `cell_value`'s; twin: negative/pred_seq_getter_box_wrong.c) ; revised before any run (test-mutator report 4, from the first run's lessons): a getter may not be applied in a `check` (refused: `unsupported_annotation`, record 0070 item 8), so the content checks of `main` became calls of helpers whose `requires` state the content (a failed content claim is a `precondition` error at the call line, not a `check`); the helpers `check_content_<k>` keep the instance and the value
#include <cerastes.h>
#include <stdlib.h>

struct pair {
  int x;
  int y;
};

CERASTES_PREDICATE bool pair_p(struct pair *p)
{
  return cerastes_owns_block(p);
}

CERASTES_PURE cerastes_seq(int) pair_values(struct pair *p)
    CERASTES_REQUIRES(pair_p(p))
{
  return cerastes_unfolding(pair_p(p), cerastes_seq_of(int, p->x, p->y));
}

struct pair *pair_make(int x, int y)
    CERASTES_ENSURES(r, pair_p(r) && pair_values(r) == cerastes_seq_of(int, x, y))
{
  struct pair *p = (struct pair *)malloc(sizeof(struct pair));
  if (p == NULL) {
    abort();
  }
  p->x = x;
  p->y = y;
  CERASTES_FOLD(pair_p(p));
  return p;
}

void pair_dispose(struct pair *p)
    CERASTES_REQUIRES(pair_p(p))
{
  CERASTES_UNFOLD(pair_p(p));
  free(p);
}

void check_content_1(struct pair *p)
    CERASTES_REQUIRES(pair_p(p) && cerastes_seq_len(pair_values(p)) == 2)
    CERASTES_ENSURES(pair_p(p) && pair_values(p) == cerastes_old_value(pair_values(p)))
{
  (void)p;
}

void check_content_2(struct pair *p)
    CERASTES_REQUIRES(pair_p(p) && cerastes_seq_len(pair_values(p)) == 2 && cerastes_seq_at(pair_values(p), 1) == 4)
    CERASTES_ENSURES(pair_p(p) && pair_values(p) == cerastes_old_value(pair_values(p)))
{
  (void)p;
}

int main(void)
{
  struct pair *p = pair_make(3, 4);
  check_content_1(p);
  check_content_2(p);
  pair_dispose(p);
  return 0;
}
