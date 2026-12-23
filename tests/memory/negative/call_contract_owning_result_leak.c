// expect: error leak @ L17
// mode: c23, c++20
// twin: tests/memory/call_contract_owning_result.c
// Pins: 0047 items 5 and 7: the twin of call_contract_owning_result.c without the `free`: the result of the body-less `owning` function is the caller's block
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_OWNING int *make(void);

void f(void)
{
  CERASTES_OWNING int *p = make();
  if (p != NULL) {
    *p = 1;
  }
}  // <- here
