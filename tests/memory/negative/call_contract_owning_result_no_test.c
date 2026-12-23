// expect: error null-dereference @ L13
// mode: c23, c++20
// twin: tests/memory/call_contract_owning_result.c
// Pins: 0047 item 5: the twin of call_contract_owning_result.c without the null test: the mark says the result is null or a block
#include <cerastes.h>
#include <stdlib.h>

CERASTES_OWNING int *make(void);

void f(void)
{
  CERASTES_OWNING int *p = make();
  *p = 1;  // <- here
  free(p);
}
