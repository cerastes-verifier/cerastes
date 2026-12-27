// expect: rejected cerastes-unsupported_declaration @ L17
// expect: rejected cerastes-unsupported_declaration @ L23
// expect: rejected cerastes-unsupported_expression @ L29
// expect: rejected cerastes-unsupported_declaration @ L29
// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_declaration @ L36
// expect: rejected cerastes-unsupported_declaration @ L43
// expect: rejected cerastes-unsupported_declaration @ L49
// expect: rejected cerastes-unsupported_declaration @ L55
// expect: rejected cerastes-unsupported_declaration @ L62
// twin: tests/scalar/array_bound_constant_unevaluated.cpp
// Pins: record 0020, question 1607: a run-time array bound is refused wherever it stands in a C++ function, one report a function: in a cast (g++ 16 evaluates `n++` and clang 21 does not), in `typeof`, under `&&` and in the untaken arm of `?:` (g++ evaluates these two too), with no side effect, in `decltype`, in a typedef, in a static local's initializer, in an inner block
#include <cerastes.h>

int cast_typeof(int n)
{
  return static_cast<__typeof__(((int (*)[n++])0)[0][0])>(3);  // <- here
}

int cast_c(int n)
{
  __typeof__(((int (*)
      [n++])0)[0][0]) v = 3;  // <- here
  return v;
}

int and_not_taken(int n)
{
  [[maybe_unused]] bool b = 0 && sizeof(int[n++]);  // <- here
  (void)b;
  return n;
}

int untaken_arm(int n)
{
  [[maybe_unused]] int v = 0 ? (int)sizeof(int[n++]) : 4;  // <- here
  (void)v;
  return n;
}

int no_side_effect(int n)
{
  { { [[maybe_unused]] int v = (int)sizeof(((int (*)[n + 1])0)[0][0]); } }  // <- here
  return n;
}

int in_decltype(int n)
{
  decltype(+((int (*)[n++])0)[0][0]) v = n;  // <- here
  return v;
}

int in_typedef(int n)
{
  typedef __typeof__(((int (*)[n++])0)[0][0]) U;  // <- here
  U u = n;
  return u;
}

int in_static_init(int n)
{
  static int v = (int)sizeof(((int (*)[n + 1])0)[0][0]);  // <- here
  return v;
}
