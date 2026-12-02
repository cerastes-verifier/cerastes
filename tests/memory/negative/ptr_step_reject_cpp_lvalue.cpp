// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_expression @ L46
// expect: rejected cerastes-unsupported_expression @ L56
// expect: rejected cerastes-unsupported_expression @ L65
// mode: c++20
// twin: tests/memory/ptr_step_cpp_lvalue.cpp
// Pins: 0065 item 6 (audit round B, finding 5 (e)): the C++ lvalue forms of a pointer update that are NOT accepted, one pin row each, each rejected at its line with unsupported_expression ('an assignment to anything but a local variable'): ++(++p), (p += 1) += 1, (++p)++, ++p = q, ++(++*pp) and (p += 1)++. The accepted forms are in ptr_step_cpp_lvalue.cpp. C++ only (in C the operand is not an lvalue and the front end refuses it)
// Pre-registered from the auditor's probe cpp_lvalue_wrong.cpp (6 refusals, c++20), before any run on the recomposed joined build: rejected
#include <cerastes.h>

int f1_pre_pre()
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  ++(++p);
  return *p;
}

int f2_compound_compound()
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  (p += 1) += 1;
  return *p;
}

int f3_pre_post()
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  (++p)++;
  return *p;
}

int f4_assign_to_pre()
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int *q = a;
  ++p = q;
  return *p;
}

int f7_pre_of_cell()
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int **pp = &q;
  ++(++*pp);
  return *q;
}

int f8_compound_then_post()
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int *w = (p += 1)++;
  return *w;
}
