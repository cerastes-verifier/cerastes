#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
struct two { struct buf a; struct buf b; };
#define LOOP CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
int o_heap(void) { struct buf *b = (struct buf *)malloc(sizeof(struct buf)); int i = 0; if (b == NULL) { return 0; }
  b->n = 0; b->data = (int *)malloc(sizeof(int));
  LOOP while (i < 3) { b->n = 1; i = i + 1; }
  free(b->data); free(b); return 0; }
int o_nested(void) { struct two t; int i = 0; t.a.n = 0; t.b.n = 0; t.a.data = (int *)malloc(sizeof(int)); t.b.data = NULL;
  LOOP while (i < 3) { if (t.a.data != NULL) { t.b.data = t.a.data; t.a.data = NULL; } i = i + 1; }
  free(t.b.data); free(t.a.data); return 0; }
int o_struct_assign(void) { struct buf b = {(int *)malloc(sizeof(int)), 1}; int i = 0;
  LOOP while (i < 3) { b.n = 2; i = i + 1; }
  free(b.data); return 0; }
int o_alias(void) { struct buf b = {(int *)malloc(sizeof(int)), 1}; struct buf *p = &b; int i = 0;
  LOOP while (i < 3) { p->n = 3; i = i + 1; }
  free(b.data); return 0; }
int o_inner_alloc(void) { int i = 0; int j = 0;
  LOOP while (i < 3) { int *p = (int *)malloc(sizeof(int)); j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2) CERASTES_DECREASES(2 - j)
    while (j < 2) { j = j + 1; }
    free(p); i = i + 1; }
  return 0; }
int main(void) { return 0; }
