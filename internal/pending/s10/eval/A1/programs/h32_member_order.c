// H32: the order of members that the tool decides in code, checked against the run (every check is true in C)
#include <cerastes.h>
struct In { int u; int v; };
struct S { int a; struct In in; int c; int arr[2]; int d; };
int main(void)
{
  struct S s = {1, {2, 3}, 4, {5, 6}, 7};
  int r1 = (&s.a < &s.c);
  int r2 = (&s.c < &s.arr[1]);
  int r3 = (&s.arr[1] < &s.d);
  int r4 = (&s.d > &s.a);
  int r5 = (&s.d >= &s.c);
  int r6 = (&s.a <= &s.d);
  int r7 = (&s.arr[0] > &s.c);
  int r8 = (&s.c >= &s.d);
  int r9 = (&s.in.u < &s.in.v);
  CERASTES_CHECK(r1 == 1 && r2 == 1 && r3 == 1 && r4 == 1 && r5 == 1 && r6 == 1 && r7 == 1 && r8 == 0 && r9 == 1);
  return 0;
}
