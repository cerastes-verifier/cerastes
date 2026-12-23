// Source of list_return_in_loop.vpr(+.map) in this directory, as the lint fixture of ListLoopTests (record 0071 item 8, audit A-2 S3: a return inside an ordinary loop of a function whose ensures hands back a list).
// Produced by: cd <a directory with this file> && build/cerastes verify ret_in_loop.c --std=c23 --keep-vpr   (the file without these three header lines, named ret_in_loop.c; the Commit 2 build df80d0ce, and the frozen Part C build build/m4.5f4/s2/c/bin gives the same bytes; it reports the listed false alarm, a permission at the return); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under its original name ret_in_loop.c.)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void spin(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 100)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (i == 3) {
      return;
    }
    i += 1;
  }
}
