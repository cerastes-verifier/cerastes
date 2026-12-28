// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c23
// c-only: C++ refuses `cerastes_owns(*w)` while the structure is incomplete (question 1019)
// twin: tests/memory/contract_incomplete_in_header.c
// Pins: question 1730 (record 0076, "Amended by S18"): a header's contract owns no structure that the .c file defines: the .c file's members decide what the contract owns
#include "../headers/incomplete_widget_contract.h"

struct widget {
  int n;
  int m;
};

void widget_set(struct widget *w, int k)
{
  w->n = k;
  w->m = k;
}
