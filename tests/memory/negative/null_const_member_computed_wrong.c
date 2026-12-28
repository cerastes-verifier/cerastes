// expect: rejected cerastes-unsupported_expression @ L10
// expect: rejected cerastes-unsupported_expression @ L15
// c-only: C++ reports the declaration alone (its member form is in null_computed_static_wrong.cpp)
// twin: tests/memory/null_const_member.c
// Pins: question 2021, the refused side: the object's own list holds a COMPUTED null for the member: refused at the list and at the member's read; `main` verifies it
#include <cerastes.h>

struct S { int* p; int n; };

static const struct S computed = {(int*)(1 - 1), 1};  // <- here

int of_a_computed_null(void)
    CERASTES_ENSURES(r, r == 1)
{
  return computed.p == 0 ? 1 : 2;  // <- here
}
