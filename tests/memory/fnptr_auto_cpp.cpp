// expect: verified
// expect: native-ok
// Pins: record 0076 items 1 and 2, question 740 (a) (was `fnptr_reject_auto_cpp.cpp`): a C++ `auto` local whose type is deduced as a function pointer, plain and of a contract type
#include <cerastes.h>

typedef int limit_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

bool plain_auto(int (*f)(int))
{
  auto g = f;
  return g != nullptr;
}

bool contract_auto(limit_fn *f)
{
  auto g = f;
  return g != nullptr;
}
