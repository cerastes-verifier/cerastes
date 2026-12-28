// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L35
// expect: rejected cerastes-unsupported_expression @ L42
// expect: rejected cerastes-unsupported_expression @ L49
// expect: rejected cerastes-unsupported_expression @ L56
// expect: rejected cerastes-unsupported_expression @ L62
// mode: c23, c++20
// twin: tests/memory/null_written_forms.c
// Pins: question 2018: a null pointer from arithmetic, `sizeof` or a function name's length is refused though the compilers agree (fail closed), in both modes
#include <cerastes.h>

// every compiler's value is null: refused all the same, for the front end's value of an expression is not the program's word
#define M ((int*)(1 - 1))

struct S { int* p; int n; };
static int g;

int* returned(void)
    CERASTES_ENSURES(r, r == 0)
{
  return M;  // <- here
}

int initialized(void)
    CERASTES_ENSURES(r, r == 1)
{
  int* p = M;  // <- here
  return p == 0 ? 1 : 2;
}

int a_static_local(void)
    CERASTES_ENSURES(r, r == 1)
{
  static int* p = M;  // <- here
  return p == 0 ? 1 : 2;
}

int a_member(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct S s = {M, 1};  // <- here
  return s.p == 0 ? 1 : 2;
}

int an_element(void)
    CERASTES_ENSURES(r, r == 1)
{
  int* t[2] = {M, &g};  // <- here
  return t[0] == 0 ? 1 : 2;
}

int* from_sizeof(void)
    CERASTES_ENSURES(r, r == 0)
{
  return (int*)(sizeof(int) - 4);  // <- here
}

int* f5(void)
    CERASTES_ENSURES(r, r == 0)
{
  return (int*)(sizeof(__func__) - 3);  // <- here
}
