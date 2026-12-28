// expect: error postcondition @ L18
// expect: error postcondition @ L24
// mode: c23, c++20
// twin: tests/memory/null_const_member.c
// Pins: question 2021: the members read as null ARE null: each claim says otherwise
#include <stddef.h>
#include <cerastes.h>

struct S { int* p; int n; };
struct T { struct S in; int m; };

static const struct S written = {0, 1};
static const struct T nested = {{0, 1}, 2};

int of_a_written_null(void)
    CERASTES_ENSURES(r, r == 2)
{
  return written.p == 0 ? 1 : 2;  // <- here
}

int of_a_nested_member(void)
    CERASTES_ENSURES(r, r == 2)
{
  return nested.in.p == 0 ? 1 : 2;  // <- here
}
