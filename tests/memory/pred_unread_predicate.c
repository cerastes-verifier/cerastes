// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: an unread predicate is not checked, so nothing can fail; the rejected read forms of the same bodies are the pins negative/pred_reject_two_parameters.c, pred_reject_body_value_clause.c and pred_reject_body_range.c (the must-fail half)
// Pins: 0069 item 1 (a predicate is read only when something names it; the read forms with such bodies are pinned in negative/pred_reject_body_*.c)
// Pre-registered from record 0069 item 1, before any run; verifies in both modes: a predicate that no contract, `fold`, `unfold` or `cerastes_unfolding` names is not read, so its body (a value clause, two parameters) is not looked at ("an unread predicate is as before")
#include <cerastes.h>

CERASTES_PREDICATE bool in_range(int lo, int hi, int v)
{
  return lo <= v && v < hi;
}

CERASTES_PREDICATE bool owns_four(int *p)
{
  return cerastes_owns_range(p, 4);
}

int main(void)
{
  return 0;
}
