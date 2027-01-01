#include <cerastes.h>
#include <stdlib.h>
struct C { const int t; int n; };
struct S { int a; int n; };
typedef int fn(int);
int one(int x) CERASTES_ENSURES(r, r == 1) { (void)x; return 1; }
int two(int x) CERASTES_ENSURES(r, r == 2) { (void)x; return 2; }
#define LOOP CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
struct S *mk(int v) CERASTES_OWNING CERASTES_ENSURES(r, r == NULL || r->n == v) { struct S *p = (struct S *)malloc(sizeof(struct S)); if (p == NULL) { return NULL; } p->a = 0; p->n = v; return p; }
int k_heap(void) { struct S *p CERASTES_OWNING = mk(5); int i = 0; if (p == NULL) { return 0; }
  CERASTES_INVARIANT(p != NULL) LOOP while (i < 3) { p->n = 9; i = i + 1; }
  CERASTES_CHECK(p->n == 5); free(p); return 0; }
int k_heap_replaced(void) { struct S *p CERASTES_OWNING = mk(5); int i = 0;
  LOOP while (i < 3) { free(p); p = mk(9); i = i + 1; }
  CERASTES_CHECK(p == NULL || p->n == 5); free(p); return 0; }
int k_heap_alias(void) { struct S *p CERASTES_OWNING = mk(5); int i = 0; struct S *q = p; if (p == NULL) { return 0; }
  LOOP while (i < 3) { q->n = 9; i = i + 1; }
  CERASTES_CHECK(p->n == 5); free(p); return 0; }
int k_heap_plain(void) { struct S *p = mk(5); int i = 0; if (p == NULL) { return 0; }
  LOOP while (i < 3) { p->n = 9; i = i + 1; }
  CERASTES_CHECK(p->n == 5); free(p); return 0; }
int k_fnptr_var(void) { fn *f = one; int i = 0;
  LOOP while (i < 3) { f = two; i = i + 1; }
  CERASTES_CHECK(f == one); return 0; }
int k_fnptr_null(void) { fn *f = one; int i = 0;
  LOOP while (i < 3) { f = NULL; i = i + 1; }
  return f(1); }
int k_ghost(void) { int i = 0; CERASTES_GHOST(int g = 5);
  LOOP while (i < 3) { CERASTES_GHOST(g = 9); i = i + 1; }
  CERASTES_CHECK(g == 5); return 0; }
int k_ptr_array(void) { int x = 5; int y = 7; int *ap[2] = {&x, &x}; int i = 0;
  LOOP while (i < 3) { ap[1] = &y; i = i + 1; }
  CERASTES_CHECK(ap[1] == &x); return 0; }
int main(void) { return 0; }
