// expect: rejected cerastes-unsupported_expression @ L18
// mode: c++20
// twin: tests/memory/const_mem_contract_old.c
// Pins: C++: `free` of a pointer to such a structure that no atom holds as a block
// Pre-registered from record 0078 item 10 (Part M), after Audit M, before any run
#include <cerastes.h>
#include <stddef.h>
#include <cstdlib>

struct item {
  const int id;
  int count;
};

void f(item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  std::free(p);  // <- here
}
