// expect: rejected cerastes-unsupported_annotation @ L16
// mode: c23, c++20
// twin: tests/memory/const_mem_contract_old.c
// Pins: `ref_to_uninit` on a variable that points to such a structure
// Pre-registered from record 0078 item 10 (Part M), after Audit M, before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

int f(struct item *q)
{
  CERASTES_REF_TO_UNINIT struct item *p = q;  // <- here
  return p != NULL;
}
