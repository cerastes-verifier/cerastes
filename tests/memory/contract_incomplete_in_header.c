// expect: verified
// expect: native-ok
// mode: c23
// c-only: C++ refuses `cerastes_owns(*w)` while the structure is incomplete (question 1019)
// Pins: record 0076, behind item 12 (question 745): the contract stands in a header, the structure is completed in the file that includes it
// Pre-registered from record 0076 (the amendment) before the run: verifies
#include "headers/incomplete_widget_contract.h"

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
  widget_set(&v, 1);
  return 0;
}
