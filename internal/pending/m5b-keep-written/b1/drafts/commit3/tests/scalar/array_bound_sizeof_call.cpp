// expect: verified
// expect: native-ok
// Pins: record 0084 C4 with question 2019 (the owner: "B"), question 2002 (`j32`): a call in a `sizeof` operand is accepted in the size of a C++ array, where the callee is declared in a verified file, nothing names the C++ library and no other effect stands there; the bound has the size of the type of the selected callee. The twin: negative/array_bound_sizeof_call_wrong.cpp
#include <cerastes.h>
int one(int k);
int which(int);
long long which(long);

int of_a_call()
    CERASTES_ENSURES(r, r == 1)
{
  int b[sizeof(one(1)) / sizeof(int)] = {};
  b[0] = 1;
  return (int)(sizeof b / sizeof b[0]);
}

int of_a_selected_overload()
    CERASTES_ENSURES(r, r == 4)
{
  int b[sizeof(which(0))] = {};
  b[3] = 1;
  return (int)(sizeof b / sizeof b[0]);
}
