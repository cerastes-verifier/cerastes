// expect: rejected cerastes-unsupported_declaration @ L12
// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c++20
// twin: tests/memory/fnptr_ct_names.cpp
// Pins: record 0076 item 1 (M7): a member function declared through a contract type has the contract on its type: the class is refused
#include <cerastes.h>
#include <stddef.h>

typedef int limit_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

struct holder  // <- here
{
  int a;
  limit_fn member;  // <- here
};

int use(holder *h)
{
  return h != NULL;
}
