// expect: error postcondition @ L16
// c-only: C++ refuses these forms for another reason (a list that skips a nested struct member)
// twin: tests/memory/null_const_member_nested_left_out.c
// Pins: question 2021: a member of a left-out nested struct IS null
#include <stddef.h>
#include <cerastes.h>

struct S { int* p; int n; };
struct T { struct S in; int m; };

static const struct T designated = {.m = 2};

int of_a_nested_left_out_member(void)
    CERASTES_ENSURES(r, r == 2)
{
  return designated.in.p == 0 ? 1 : 2;  // <- here
}
