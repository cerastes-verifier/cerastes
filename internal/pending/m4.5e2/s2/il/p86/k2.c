/* P86 extra: members and mixed objects */
struct S { int x; int y; int a[4]; };
int ga[4];
struct S gs;
int f(struct S *p)
{
  struct S l;
  int a[4] = {1, 2, 3, 4};
  int c1 = &l.x < &l.y;        /* m1 local structure members */
  long d1 = &l.y - &l.x;       /* m2 */
  int c2 = &p->x < &p->y;      /* m3 members through a pointer */
  long d2 = &p->y - &p->x;     /* m4 */
  int c3 = &a[0] < &ga[0];     /* m5 local vs global array */
  long d3 = &a[0] - &ga[0];    /* m6 */
  int c4 = &gs.a[1] < &gs.a[2];/* m7 member array of a global */
  long d4 = &gs.a[3] - &gs.a[0];/* m8 */
  int c5 = &l.a[1] < &l.a[2];  /* m9 member array of a local */
  long d5 = &p->a[3] - p->a;   /* m10 */
  return c1 + (int)d1 + c2 + (int)d2 + c3 + (int)d3 + c4 + (int)d4 + c5 + (int)d5 + a[0];
}
int main(void) { return 0; }
