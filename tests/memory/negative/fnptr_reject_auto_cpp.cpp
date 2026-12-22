// expect: rejected cerastes-unsupported_type @ L12
// expect: rejected cerastes-unsupported_type @ L18
// twin: tests/memory/fnptr_local_reassign.c
// Pins: record 0076 items 1, 2 (fail closed): a C++ `auto` local whose type is deduced as a function pointer is refused, plain and of a contract type
#include <cerastes.h>

typedef int limit_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

bool plain_auto(int (*f)(int))
{
  auto g = f;  // <- here
  return g != nullptr;
}

bool contract_auto(limit_fn *f)
{
  auto g = f;  // <- here
  return g != nullptr;
}
