// expect: error postcondition @ L18
// expect: error postcondition @ L25
// expect: error postcondition @ L31
// expect: error postcondition @ L37
// expect: error postcondition @ L44
// expect: error postcondition @ L52
// expect: error postcondition @ L61
// mode: c23, c++20
// twin: tests/scalar/sizeof_operand_types.c
// Pins: record 0084 C7, the must-fail side of sizeof_operand_types.c: the accepted operands keep the compilers' values, so a wrong claim is reported
#include <cerastes.h>

struct s { int a; long b; };

int of_a_star(int* p)
    CERASTES_ENSURES(r, r == 8)
{
  return (int)sizeof *p;  // <- here
}

int of_an_array_ratio(void)
    CERASTES_ENSURES(r, r == 4)
{
  [[maybe_unused]] int a[3] = {1, 2, 3};
  return (int)(sizeof a / sizeof a[0]);  // <- here
}

int of_a_member_of_a_null_pointer(void)
    CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(((struct s*)0)->b);  // <- here
}

int of_a_conditional(int c, int* p, const int* q)
    CERASTES_ENSURES(r, r == 8)
{
  return (int)sizeof(*(c ? p : q));  // <- here
}

int of_a_bound(void)
    CERASTES_ENSURES(r, r == 8)
{
  [[maybe_unused]] char b[sizeof(int)];
  return (int)sizeof b;  // <- here
}

int of_a_typeof_of_an_effect(void)
    CERASTES_ENSURES(r, r == 1)
{
  int x = 0;
  __typeof__(x++) y = x;
  return x + y;  // <- here
}

enum color { red, green };

int of_an_operator_over_an_enumeration(void)
    CERASTES_ENSURES(r, r == 3)
{
  [[maybe_unused]] enum color c = green;
  return (int)(sizeof(-c) + sizeof(~c) + sizeof(c << 1));  // <- here
}

