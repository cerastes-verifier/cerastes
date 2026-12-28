// expect: rejected cerastes-unsupported_annotation @ L14
// c-only: in C++ the block's own refusal comes first (negative/const_mem_reject_cpp_owning_param.cpp)
// twin: tests/memory/const_mem_contract_old.c
// Pins: `owning(n)` on a parameter over elements with a `const` member
// Pre-registered from record 0078 item 10 (Part M), after Audit M, before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

void f(CERASTES_OWNING_N(2) struct item *p);  // <- here
