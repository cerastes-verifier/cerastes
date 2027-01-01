// H32 twin: the opposite answers must not be proved
#include <cerastes.h>
struct In { int u; int v; };
struct S { int a; struct In in; int c; int arr[2]; int d; };
int main(void)
{
  struct S s = {1, {2, 3}, 4, {5, 6}, 7};
  int r1 = (&s.a < &s.c);
  int r3 = (&s.arr[1] < &s.d);
  CERASTES_CHECK(r1 == 0 || r3 == 0);
  return 0;
}
