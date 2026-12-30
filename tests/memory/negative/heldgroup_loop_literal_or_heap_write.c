// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/heldgroup_loop_literal_beside_heap_write.c
// Pins: 0087 item 5: the loop's pointer is the literal or a `malloc`ed cell, and the loop writes through it: only a `malloc`ed cell may be written, so `permission` at the write (before: an internal error)
// Expected from record 0087 item 5 and table T-G, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

static int flag(void)
    CERASTES_ENSURES(r, r == 0 || r == 1)
{
  return 1;
}

int main(void)
{
  char *m = (char *)malloc(1);
  if (m == NULL) {
    return 0;
  }
  *m = 'q';
  char *c = (char *)"abc";
  if (flag() == 0) {
    c = m;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *c = 'x';  // <- here
    i += 1;
  }
  free(m);
  return 0;
}
