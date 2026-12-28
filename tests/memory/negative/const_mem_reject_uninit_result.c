// expect: rejected cerastes-unsupported_annotation @ L14
// mode: c23, c++20
// twin: tests/memory/const_mem_contract_old.c
// Pins: `ref_to_uninit` on a function that returns a pointer to such a structure
// Pre-registered from record 0078 item 10 (Part M), after Audit M, before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

CERASTES_REF_TO_UNINIT struct item *mk(void);  // <- here
