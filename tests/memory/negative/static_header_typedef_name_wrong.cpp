// expect: error check @ L21
// twin: tests/memory/static_header_typedef_name.cpp
// Pins: record 0076 item 8, question 841: the caller's `check` of the shared object is off by one
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_typedef_name.h"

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
  CERASTES_CHECK(slot.x == 2);  // <- here
  struct holder h = {nullptr};
  arm(&h);
  CERASTES_CHECK(h.cb == tag);
  return 0;
}
