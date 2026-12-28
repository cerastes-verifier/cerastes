#include <limits.h>
#include <stddef.h>
extern int printf(const char*, ...);
enum { W = 2 * 8, X = W * 2 + (int)sizeof(int), Y };
static const int cc = W + 1;
struct S { int a[W + 1]; int b : W; char c[X]; };
static int f(int n) { const int k = W + 3; static const int s = X + W; enum { L = X + 1, L2 = L + W }; int a[W + L] = {[W] = X, [L - 1] = Y}; switch (n) { case W + 1: return 1; case L2 ... L2 + W: return 2; } struct S z = {.b = W - 10, .c = {[X - 1] = 3}}; return k + s + a[W] + a[L - 1] + z.b + z.c[X - 1] + (int)offsetof(struct S, c[W]) + _Generic(X + 1, int: W + 5, long: 3) + (int)sizeof(struct S[W]) + ((struct S){.a = {W + 2}}).a[0]; }
int g(int n, int v[static W + 1], int w[n + W][X]) { int vla[n + W][X + 1]; return (int)sizeof(vla) + (int)sizeof(w[0]) + v[0] + __builtin_choose_expr(W + 1 > 3, X + 1, 2) + __builtin_constant_p(W + 1); }
int h(void) { return (W + 1 > 3 && X) ? cc + Y : INT_MAX; }
int main(void) { int v[W + 1] = {1}; printf("%d %d %d %d\n", f(3), f(17), g(2, v, 0), h()); }
