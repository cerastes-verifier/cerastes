// expect: error postcondition @ L25
// mode: c23, c++20
// twin: tests/memory/cover_read_body_cell.c
// Pins: the returned cell holds 7 while the structure's last leaf holds 5: a read of *r routed to that leaf would accept the fact
// Pre-registered from record 0055 item 3, "The read of a covered place" (the same holds for every read of *r in the ensures) before any run with the fix: postcondition at return &g, as on the frozen base (measured)
#include <cerastes.h>
#include <stdlib.h>

struct two {
  int a;
  int b;
};

int *make(int k)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5)
{
  static struct two s;
  static int g;
  if (k == 1) {
    s.a = 5;
    return &s.a;
  }
  g = 7;
  s.b = 5;
  return &g;  // <- here
}
