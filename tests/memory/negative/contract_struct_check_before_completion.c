// expect: rejected incomplete_type_not_allowed @ L15
// mode: c23
// c-only: C++ refuses the contract itself while the structure is incomplete (question 1019)
// twin: tests/memory/contract_incomplete_in_header.c
// Pins: record 0076, behind item 12: only contracts carry the flag: a `check` in a body that names the incomplete structure is still the error
// Pre-registered from record 0076 (the amendment) and the analyst's report before the run
#include <cerastes.h>

struct widget;

void widget_reset(struct widget *w)
    CERASTES_REQUIRES(cerastes_owns(*w))
    CERASTES_ENSURES(cerastes_owns(*w))
{
  CERASTES_CHECK(cerastes_owns(*w));  // <- here
}

struct widget {
  int n;
};
