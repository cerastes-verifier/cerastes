// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c++20
// twin: tests/memory/const_mem_contract_old.c
// Pins: C++: the same in a definition that frees it
// Pre-registered from record 0078 item 10 (Part M), after Audit M, before any run
#include <cerastes.h>
#include <stddef.h>
#include <cstdlib>

struct item {
  const int id;
  int count;
};

void f(CERASTES_OWNING item *p)  // <- here
{
  std::free(p);
}
