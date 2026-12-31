#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ncc(size_t k, const char *s, size_t n) { return !(k < n) || s[k] != 'a'; }
struct S { int x; int arr[2]; };
void consume(char *s) CERASTES_REQUIRES(cerastes_owns_string(s));
void f(char *s, int c) CERASTES_REQUIRES(cerastes_owns_string(s) && cerastes_strlen(s) == 2) { int a[2] = {1, 2}; consume(s);
 CERASTES_CHECK(cerastes_strlen(s) != 2 || cerastes_forall(nn, a, 2));
 (void)c; (void)a[0]; }
