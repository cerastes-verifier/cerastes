// expect: rejected cerastes-unsupported_declaration @ L16
// mode: c++20
// twin: tests/memory/const_mem_contract_old.c
// Pins: C++: an `owning` member that points to such a type
// Pre-registered from record 0078 item 10 (Part M), after Audit M, before any run
#include <cerastes.h>
#include <stddef.h>
#include <cstdlib>

struct item {
  const int id;
  int count;
};

struct holder {
  CERASTES_OWNING item *p;  // <- here
  int z;
};

void f(holder *h)
    CERASTES_REQUIRES(cerastes_owns(*h))
    CERASTES_ENSURES(cerastes_owns(*h))
{
  h->z = 1;
}
