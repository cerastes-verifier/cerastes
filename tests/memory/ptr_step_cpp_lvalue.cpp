// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0065 item 6 (audit round B, finding 5 (e)): C++ makes the prefix and compound forms lvalues, and these three are accepted and exact: a write through a prefix step (*++p = 7 writes a[1]), a subscript of a compound update ((p += 1)[1] = 9 writes a[2]) and a read through a compound update (*(p += 2) is a[2]); the wrong twins are tests/memory/negative/ptr_step_cpp_lvalue_wrong.cpp, the refused lvalue forms ptr_step_reject_cpp_lvalue.cpp. C++ only: in C those forms are not lvalues
// Pre-registered from the auditor's probe cpp_lvalue2.cpp (f5 to f7 verify), before any run on the recomposed joined build: verifies
#include <cerastes.h>

int f5_deref_pre()
    CERASTES_ENSURES(r, r == 7)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  *++p = 7;
  return a[1];
}

int f6_subscript_compound()
    CERASTES_ENSURES(r, r == 9)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  (p += 1)[1] = 9;
  return a[2];
}

int f7_deref_compound_value()
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int v = *(p += 2);
  return v;
}
