// expect: rejected cerastes-unsupported_annotation @ L15
// c-only: C++ refuses the owning block first (negative/const_mem_reject_cpp_owning_param.cpp)
// twin: tests/memory/const_mem_contract_says.c
// Pins: an `owning` parameter of a function without a body
// Pre-registered from record 0078 item 10 and question 1549, before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

// Another unit defines it.
void take(CERASTES_OWNING struct item *p);  // <- here

int ident(int a)
{
  return a;
}
