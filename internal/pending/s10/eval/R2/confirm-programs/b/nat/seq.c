#include <stdio.h>
#include <stdlib.h>
struct S { int v; };
static int bump(int *p) { *p = *p + 1; return *p; }
struct O { struct S s; int k; };
int main(void) {
  { int x = 0; int *p = &x; int y = *(p + x++); printf("deref_inc %d ", y); }
  { int x = 0; int *p = &x; int y = p[x++]; printf("idx_inc %d ", y); }
  { int x = 5; int *p = &x; int y = *(p + (x = 0)); printf("deref_asg %d ", y); }
  { int x = 1; int *p = &x; int y = *(p + --x); printf("predec %d ", y); }
  { int x = 1; int *p = &x; int y = *(p + (x -= 1)); printf("cmpd %d ", y); }
  { int x = 0; int *p = &x; *(p + x++) = 7; printf("store_inc %d ", x); }
  { int x = 0; int *p = &x; *(p + x++) += 7; printf("cstore_inc %d ", x); }
  { int x = 0; int *p = &x; (*(p + x++))++; printf("incinc %d ", x); }
  { struct S s = {0}; struct S *p = &s; struct S t = *(p + s.v++); printf("scopy %d ", t.v); }
  { struct S s = {0}; struct S *p = &s; int y = (p + s.v++)->v; printf("arrow %d ", y); }
  { int x = 0; int a[2] = {((struct S){bump(&x)}).v, x}; printf("list %d%d ", a[0], a[1]); }
  { int x = 0; int a[2] = {x, ((struct S){bump(&x)}).v}; printf("listrev %d%d ", a[0], a[1]); }
  { struct S s = {0}; struct O o = {s, ((struct S){bump(&s.v)}).v}; printf("listagg %d%d ", o.s.v, o.k); }
  { struct S s = {0}; struct O o = {s, bump(&s.v)}; printf("listaggplain %d%d", o.s.v, o.k); }
  printf("\n"); return 0; }
