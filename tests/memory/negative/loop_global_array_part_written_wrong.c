// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/loop_global_array_part.c
// Pins: a function that holds only array parts of a structure global, with a loop: the key of the structure is a liveness-only place and its arrays are range places (record 0085 item 1, E1 and E18); the loop writes the part and the check asks for the value it had at the entry
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct s {
  int a[4];
};

struct s gs;

int f(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100 && cerastes_owns(gs.a) && gs.a[0] == 1)
    CERASTES_ENSURES(r, cerastes_owns(gs.a))
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    gs.a[0] = 7;
    i++;
  }
  CERASTES_CHECK(gs.a[0] == 1);
  free(p);
  return 0;
}
