// expect: error postcondition @ L20
// expect: error postcondition @ L26
// expect: error postcondition @ L34
// expect: error postcondition @ L43
// expect: error postcondition @ L50
// expect: error postcondition @ L58
// expect: error postcondition @ L66
// expect: error postcondition @ L72
// expect: error postcondition @ L80
// c-only: `(void*)0` as a null arm, compound literals are C
// twin: tests/scalar/sizeof_operand_types_c.c
// Pins: record 0084 C7, the must-fail side of sizeof_operand_types_c.c: the accepted operands keep the compilers' values
#include <cerastes.h>

struct s { int a; long b; };

int of_a_null_arm(int c, int* p)
    CERASTES_ENSURES(r, r == 1)
{
  return (int)sizeof(*(c ? (void*)0 : p));  // <- here
}

int of_a_compound_literal(void)
    CERASTES_ENSURES(r, r == 12)
{
  return (int)sizeof((struct s){0, 0});  // <- here
}

int of_a_const_name(void)
    CERASTES_ENSURES(r, r == 1)
{
  const int k = 3;
  __typeof__(k) first = 4;
  return first;  // <- here
}

int helper(int k) CERASTES_ENSURES(r, r == k) { return k; }

int of_a_typeof_of_a_function_address(void)
    CERASTES_ENSURES(r, r == 0)
{
  __typeof__(&helper) p = 0;
  return p == 0;  // <- here
}

int of_operators_over_a_function_pointer(void)
    CERASTES_ENSURES(r, r == 8)
{
  [[maybe_unused]] int (*fp)(int) = 0;
  return (int)sizeof(fp == 0);  // <- here
}

enum fixed : unsigned char { low = 1 };

int of_a_fixed_enumerator_inside_an_operator(void)
    CERASTES_ENSURES(r, r == 1)
{
  return (int)sizeof(low + 0);  // <- here
}

struct three { char a[3]; };

int of_a_statement_expression(void)
    CERASTES_ENSURES(r, r == 1)
{
  return (int)sizeof(({ int t = 0; t; }));  // <- here
}

int of_types_without_atomic(void)
    CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(struct three);  // <- here
}

long twice(int k);
int of_a_redeclared_function(void)
    CERASTES_ENSURES(r, r == 4)
{
  __typeof__(twice(1)) x = 0;
  return (int)sizeof(x) + (int)x;  // <- here
}
