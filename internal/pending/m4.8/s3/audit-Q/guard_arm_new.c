#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ncc(size_t k, const char *s, size_t n) { return !(k < n) || s[k] != 'a'; }
struct S { int x; int arr[2]; };
void consume(char *s) CERASTES_REQUIRES(cerastes_owns_string(s));
void f(int c) { int a[2] = {1, 2}; const int *p = NULL; { int x[3] = {1, 2, 3}; p = x; (void)x[0]; }
 int k = 0;
 CERASTES_INVARIANT(0 <= k && k <= 1)
 CERASTES_DECREASES(1 - k)
 CERASTES_INVARIANT(p != NULL ? cerastes_forall(nn, a, 2) : true)
 while (k < 1) { k = k + 1; }
 (void)a[0]; (void)c; }
