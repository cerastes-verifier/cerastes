// expect: verified
// expect: native-ok
// Pins: record 0076 item 8, question 841: a structure that a `typedef` names for linkage is shared: an `inline` variable and a function of that type may be named
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "headers/static_header_typedef_name.h"

void bump(void)
{
  slot.x = slot.x + 1;
}

void arm(struct holder *h)
{
  h->cb = tag;
}

int main()
{
  slot.x = 0;
  bump();
  CERASTES_CHECK(slot.x == 1);
  struct holder h = {nullptr};
  arm(&h);
  CERASTES_CHECK(h.cb == tag);
  return 0;
}
