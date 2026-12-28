// expect: rejected cerastes-unsupported_declaration @ L17
// mode: c++20
// twin: tests/memory/const_mem_contract_old.c
// Pins: C++: an `owning` local
// Pre-registered from record 0078 item 10 (Part M), after Audit M, before any run
#include <cerastes.h>
#include <stddef.h>
#include <cstdlib>

struct item {
  const int id;
  int count;
};

void f(void)
{
  CERASTES_OWNING item *p = (item *)std::malloc(sizeof(item));  // <- here
  if (p == NULL) {
    return;
  }
  std::free(p);
}
