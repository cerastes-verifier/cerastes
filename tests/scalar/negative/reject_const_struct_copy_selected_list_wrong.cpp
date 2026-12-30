// expect: rejected cerastes-unsupported_expression @ L12
// twin: tests/scalar/const_struct_copy_negative_member.c
// Pins: record 0084 C1 (e) (question 2161): the same copy where the object's value is a list that a condition picked, which the front end folded without keeping
// what was written; the object is refused where it is declared, so the copy reads nothing. The claim is the front end's value, so only the refusal fails the test.
#include <cerastes.h>

struct S { int x; int y; };

int of_a_copy()
    CERASTES_ENSURES(r, r == 2)
{
  const S u = (sizeof(int) == 4) ? S{2, 3} : S{4, 5};  // <- here
  S t = u;
  return t.x;
}
