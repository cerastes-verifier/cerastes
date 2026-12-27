// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L32
// expect: rejected cerastes-unsupported_expression @ L39
// expect: rejected cerastes-unsupported_expression @ L46
// expect: rejected cerastes-unsupported_expression @ L53
// twin: tests/scalar/array_bound_accepted_forms.cpp
// Pins: record 0020, question 1609: one bound for each kind of thing off the closed list, each harmless by itself: a call of a library `constexpr` function, a statement expression, an assignment, a trait, `__builtin_constant_p`, a read of a plain variable, `new`
#include <numeric>
#include <cerastes.h>
int call() { return (int)sizeof(((int (*)[std::gcd(6, 9)])0)[0][0]); }  // <- here

int statement_expression()
{
  // no effect and no loop
  // in the statement expression
  return (int)sizeof(((int (*)[({ int q = 3; q; })])0)[0][0]);  // <- here
}

int assignment(int n)
{
  // never taken
  // by any compiler
  return (int)sizeof(((int (*)[true ? 3 : (n = 2)])0)[0][0]);  // <- here
}

int trait()
{
  // the front end folds it
  // to three
  return (int)sizeof(((int (*)[__is_same(int, int) ? 3 : 4])0)[0][0]);  // <- here
}

int constant_p()
{
  // of a literal
  // every compiler says yes
  return (int)sizeof(((int (*)[__builtin_constant_p(3) ? 3 : 4])0)[0][0]);  // <- here
}

int plain_variable(int n)
{
  // the arm that reads it
  // is never taken
  return (int)sizeof(((int (*)[true ? 3 : n])0)[0][0]);  // <- here
}

int allocation()
{
  // the operand of the inner sizeof
  // is not on the list
  return (int)sizeof(((int (*)[sizeof(new int)])0)[0][0]);  // <- here
}
