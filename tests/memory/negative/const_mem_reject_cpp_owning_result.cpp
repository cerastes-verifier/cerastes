// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c++20
// twin: tests/memory/const_mem_contract_old.c
// Pins: C++: an `owning` result
// Pre-registered from record 0078 item 10 (Part M), after Audit M, before any run
#include <cerastes.h>
#include <stddef.h>
#include <cstdlib>

struct item {
  const int id;
  int count;
};

CERASTES_OWNING item *mk(void);  // <- here
