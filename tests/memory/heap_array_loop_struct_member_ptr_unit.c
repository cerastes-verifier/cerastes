// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19a (S11 Part A; was the listed false alarm of H1's audit issue 2): a loop that writes through `r = &s->b`, a pointer into a heap structure's `int` member whose structure pointer `s` the loop does not name, in a unit where `g` allocates `n * sizeof(int)`: S11 gave the pointer its cell place, so the program verifies
// The program is the negative pin's, unchanged but for the removed error-line mark
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct pair { int a; int b; };
int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *r = NULL;
  struct pair *s = (struct pair *)malloc(sizeof(struct pair));
  if (s == NULL) {
    return -1;
  }
  s->a = 1;
  s->b = 1;
  r = &s->b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    i++;
  }
  free(s);
  return 0;
}
