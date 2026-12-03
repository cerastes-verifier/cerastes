// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/range_struct_past_end.c
// Pins: 0065 item 11 (question 343, Part X): &p[1] under owns(*p), a cell atom on one structure only: element 1 is not held, so passing it to a callee with no atom on its parameter fails the new row at the call (today an internal error, exit 3)
// Pre-registered from record 0065 item 11 (Part X), before any run: one permission at the call. UNSURE: record 0064 item 7 lists this shape beside the exit 3 without saying what the row reports once it exists
#include <cerastes.h>

struct P {
  int x;
  int y;
};

void sink(struct P *)
{
  (void)0;
}

void pass_second(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  sink(&p[1]);  // <- here
}
