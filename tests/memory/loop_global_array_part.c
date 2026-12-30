// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a function that holds only array parts of a structure global, with a loop: the key of the structure is a liveness-only place and its arrays are range places (record 0085 item 1, E1 and E18); a loop that stores a heap cell
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct s {
  int a[4];
};

struct s gs;

int f(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100 && cerastes_owns(gs.a))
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
    *p = 1;
    i++;
  }
  free(p);
  return 0;
}
