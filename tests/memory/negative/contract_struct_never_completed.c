// expect: rejected incomplete_type_not_allowed @ L11
// mode: c23, c++20
// twin: tests/memory/contract_incomplete_in_header.c
// Pins: record 0076, behind item 12: a contract of a function over a structure that the unit never completes is the same error as before
// Pre-registered from record 0076 (the amendment) before the run
#include <cerastes.h>
#include <stddef.h>

struct widget;

void widget_reset(struct widget *w) CERASTES_REQUIRES(cerastes_owns(*w));  // <- here

int main(void)
{
  return 0;
}
