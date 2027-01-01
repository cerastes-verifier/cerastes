#include <cerastes.h>
#include <stddef.h>
struct H { int *p; int k; };
#define LOOP CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
int w_member(void) { struct H h = {NULL, 0}; int i = 0; int n = 0;
  LOOP while (i < 3) { int x = i; h.p = &x; i = i + 1; }
  if (h.p != NULL) { n = 1; } return n; }
int w_elem(void) { int *ap[2] = {NULL, NULL}; int i = 0; int n = 0;
  LOOP while (i < 3) { int x = i; ap[1] = &x; i = i + 1; }
  if (ap[1] != NULL) { n = 1; } return n; }
int w_ptrptr(void) { int *q = NULL; int **pp = &q; int i = 0; int n = 0;
  LOOP while (i < 3) { int x = i; *pp = &x; i = i + 1; }
  if (q != NULL) { n = 1; } return n; }
int w_inner(void) { int *q = NULL; int i = 0; int j = 0; int n = 0;
  LOOP while (i < 3) { j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2) CERASTES_DECREASES(2 - j)
    while (j < 2) { int x = j; q = &x; j = j + 1; }
    if (q != NULL) { n = 1; } q = NULL; i = i + 1; }
  return n; }
int w_literal(void) { int *q = NULL; int i = 0;
  LOOP while (i < 3) { q = &(int){7}; i = i + 1; }
  return *q; }
int w_struct_copy(void) { struct H h = {NULL, 0}; struct H g; int i = 0;
  LOOP while (i < 3) { int x = i; struct H t = {&x, 1}; h = t; i = i + 1; }
  g = h; return g.k; }
int w_array(void) { int *q = NULL; int i = 0;
  LOOP while (i < 3) { int a[2] = {i, i}; q = a; i = i + 1; }
  return *q; }
int main(void) { return 0; }
