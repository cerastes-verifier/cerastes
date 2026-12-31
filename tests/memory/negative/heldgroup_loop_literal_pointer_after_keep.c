// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/heldgroup_loop_literal_pointer_read.c
// Pins: 0087 item 5: in a unit with a heap call, a callee keeps a share of a literal and a loop reads through a local pointer into it: the heap place's subtraction and the group's rows meet, `permission` at the loop (before: an internal error). The program is correct and is refused: `main` need not give the share back, and the loop asks for it (record 0087 item 5, questions 1925 (a) and 2207)
// Expected from record 0087 item 5 and table T-G, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

// Keeps a share of the character it is lent and gives the liveness cell back.
void keep_char(const char *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int main(void)
{
  const char *c = "abc";
  keep_char(c);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {  // <- here
    if (*c == 'a') {
    }
    i += 1;
  }
  return 0;
}

// A heap call in the unit: without one there was no internal error.
void u_heap(void)
{
  int *p = (int *)malloc(sizeof(int));
  free(p);
}
