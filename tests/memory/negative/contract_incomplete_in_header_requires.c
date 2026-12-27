// expect: error precondition @ L22
// mode: c23
// c-only: C++ refuses `cerastes_owns(*w)` while the structure is incomplete (question 1019)
// twin: tests/memory/contract_incomplete_in_header.c
// Pins: record 0076, behind item 12: the header's `requires` is asked at the call: -1 is off by one
// Pre-registered from record 0076 (the amendment) before the run
#include "../headers/incomplete_widget_contract.h"

struct widget {
  int n;
};

void widget_set(struct widget *w, int k)
{
  w->n = k;
}

int main(void)
{
  struct widget v = {0};
  // one below the bound
  widget_set(&v, -1);
  return 0;
}
