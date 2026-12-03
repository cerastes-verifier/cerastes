/* P86 extra: constant folds of pointer arithmetic, comparison and difference over address constants */
int ga[5];
int gb[5];
struct S { int x; int y; };
struct S gs;
int f(int i)
{
  int a[4] = {1, 2, 3, 4};
  int b[4] = {1, 2, 3, 4};
  long d1 = &a[3] - a;           /* k1 same local array */
  long d2 = &a[3] - &b[1];       /* k2 two local arrays */
  long d3 = &ga[3] - ga;         /* k3 same global array */
  long d4 = &ga[3] - &gb[1];     /* k4 two global arrays */
  long d5 = &gs.y - &gs.x;       /* k5 two members */
  int c1 = &a[1] < &a[2];        /* k6 same local array */
  int c2 = &a[1] < &b[1];        /* k7 two local arrays */
  int c3 = &ga[1] < &ga[2];      /* k8 same global array */
  int c4 = &ga[1] < &gb[1];      /* k9 two global arrays */
  int c5 = &gs.x < &gs.y;        /* k10 two members */
  int c6 = &a[4] == &b[0];       /* k11 one past vs other array, equality */
  int c7 = ga + 5 == gb;         /* k12 global one past vs other array, equality */
  int c8 = &a[1] != &a[2];       /* k13 */
  int c9 = (ga + 2) - ga;        /* not long: int */
  long d6 = (ga + 2) - ga;       /* k14 */
  int c10 = a + 1 < a + 2;       /* k15 */
  int c11 = ga + i < ga + 2;     /* k16 non-constant */
  return (int)(d1 + d2 + d3 + d4 + d5) + c1 + c2 + c3 + c4 + c5 + c6 + c7 + c8 + c9 + (int)d6 + c10 + c11 + i;
}
int main(void) { return f(0); }
