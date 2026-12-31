#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
struct M { int n; int m[2][2]; };
void f(struct M *p, struct M *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && p->m[1][0] == 3 && q->n == 4)
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*q))
{
  int i = 0;
  LOOP3(i) { p->n = i; q->m[0][0] = i; i = i + 1; }
}
int main(void) { return 0; }
