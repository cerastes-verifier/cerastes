// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L30
// expect: rejected cerastes-unsupported_expression @ L40
// expect: rejected cerastes-unsupported_expression @ L49
// c-only: a computed `(void*)` null arm, `_Generic` and `__builtin_choose_expr` are C
// twin: tests/scalar/sizeof_operand_types.c
// Pins: record 0084 C7 "Where": the operand is judged wherever it stands, in a `static_assert`, a `case`, a contract, a loop invariant and a contract on a function that a system header declared first. Each claim is the front end's own value. (An operand inside a bound is record 0084 C4's, with tests of its own.)
#include <netinet/ip.h>
#include <unistd.h>
#include <cerastes.h>

unsigned long of_a_static_assert(void) CERASTES_ENSURES(r, r == 1)
{
  static_assert(sizeof(__builtin_choose_expr(1, 1, 2L)) == 4, "the front end's");  // <- here
  return 1;
}

int of_a_case(int n) CERASTES_REQUIRES(n == 4) CERASTES_ENSURES(r, r == 1)
{
  switch (n) {
  case sizeof(*(1 ? (void*)(0 ? n : 0) : (int*)0)):  // <- here
    return 1;
  default:
    return 0;
  }
}

unsigned long of_a_contract(void)
    CERASTES_ENSURES(r, r == sizeof(_Generic(((struct iphdr*)0)->ihl, unsigned int: (int)0, default: (long)0)))  // <- here
{
  return 4;
}

int of_a_loop_invariant(int n, [[maybe_unused]] int* p)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && sizeof(*(1 ? (void*)((void)0, 0) : p)) == 4)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
  return i;
}

unsigned int alarm(unsigned int s)
    CERASTES_ENSURES(r, r == sizeof(_Generic(s, unsigned int: 1, default: 2L)))  // <- here
{
  return 4;
}
