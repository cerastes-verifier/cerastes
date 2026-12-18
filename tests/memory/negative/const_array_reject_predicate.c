// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: M8: a predicate whose body names K is refused (a read-only block needs a holder, which a predicate cannot be)
// Pre-registered from record 0075 item 11 (b), item 9 (Part C2), before any run: rejected cerastes-predicate at the declaration (as lit_reject_predicate.c; corrected below)
// Corrected after its first run (question 160): the first run (edg-backend-c4) gave `unsupported_expression` at the predicate body's read of K (the annotation scan's refusal), not `cerastes-predicate` at the declaration; the encoder refuses first, with the same refusal of a read of K outside a function holding it; the row is moved to the read, which is the cause
#include <cerastes.h>
#include <stddef.h>
const int K[3] = {1, 2, 3};

CERASTES_PREDICATE bool first_one(int i)
{
  return K[i] == 1;  // <- here
}

int user(int i)
    CERASTES_REQUIRES(0 <= i && i < 3 && first_one(i))
{
  return K[0] - 1;
}
