// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/ptr_spec_order_statement.c
// Pins: 0065 item 7, '"One object" in an ordering or a difference is one BLOCK of the model' (audit round C-a finding 2, question 529): two members of one structure are different blocks in an annotation, so the statement `p < q` over `&gs.x` and `&gs.y` is FALSE and a check of it is reported (C orders the members; the annotation is stricter, fail closed). The negation `!(p < q)` HOLDS there, which C contradicts: NO test expects that (the owner decides; handoff §8). The pointers are locals because the written `check(&gs.x < &gs.y)` is an integer constant the front end folds, refused at its C line (item 1, question 478; its pin family is ptr_spec_reject_static_pairs.c)
// Pre-registered from the orchestrator's correction (item 8, finding 2), before any run: error check at the check. UNSURE: whether a pointer-comparison row also prints (the statement draws none)
#include <cerastes.h>

struct G {
  int x;
  int y;
};

struct G gs;

int main(void)
{
  int *p = &gs.x;
  int *q = &gs.y;
  CERASTES_CHECK(p < q);  // <- here
  *p = 0;
  *q = 0;
  return 0;
}
