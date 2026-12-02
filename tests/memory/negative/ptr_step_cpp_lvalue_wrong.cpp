// expect: error postcondition @ L16
// expect: error postcondition @ L25
// expect: error postcondition @ L34
// mode: c++20
// twin: tests/memory/ptr_step_cpp_lvalue.cpp
// Pins: 0065 item 6 (audit round B, finding 5 (e)): the twin of ptr_step_cpp_lvalue.cpp: each function claims a wrong value of the same C++ lvalue form (the write of *++p = 7 is a[1], not a[0]; (p += 1)[1] = 9 writes a[2], not a[1]; *(p += 2) reads 3, not 1): postcondition at the return
// Pre-registered from the auditor's probe cpp_lvalue2.cpp (w5 to w7 fail), before any run on the recomposed joined build
#include <cerastes.h>

int w5_deref_pre()
    CERASTES_ENSURES(r, r == 7)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  *++p = 7;
  return a[0];
}

int w6_subscript_compound()
    CERASTES_ENSURES(r, r == 9)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  (p += 1)[1] = 9;
  return a[1];
}

int w7_deref_compound_value()
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int v = *(p += 2);
  return v;
}
