// expect: error postcondition @ L18
// expect: error postcondition @ L24
// c-only: C++ takes neither a `const` object without an initializer nor, under -Werror, a list that leaves a member out
// twin: tests/memory/null_const_member_left_out.c
// Pins: question 2021: the left-out members ARE null
#include <stddef.h>
#include <cerastes.h>

struct S { int* p; int n; };
struct T { struct S in; int m; };

static const struct S left_out = {.n = 1};
static const struct S no_initializer;

int of_a_left_out_member(void)
    CERASTES_ENSURES(r, r == 2)
{
  return left_out.p == 0 ? 1 : 2;  // <- here
}

int of_no_initializer(void)
    CERASTES_ENSURES(r, r == 2)
{
  return no_initializer.p == 0 ? 1 : 2;  // <- here
}
