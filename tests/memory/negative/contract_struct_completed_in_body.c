// expect: rejected incomplete_type_not_allowed @ L11
// mode: c23, c++20
// twin: tests/memory/contract_incomplete_in_header.c
// Pins: record 0076, behind item 12 (issue #70): a structure that only the function's body completes is incomplete at the end of the unit as far as the contract sees: the error stays
// Pre-registered from record 0076 (the amendment) and the analyst's report before the run
#include <cerastes.h>

struct widget;

void widget_reset(struct widget *w)
    CERASTES_REQUIRES(cerastes_owns(*w))  // <- here
{
  struct widget {
    int n;
  };
}
