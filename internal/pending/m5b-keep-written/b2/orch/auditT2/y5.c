#include <cerastes.h>
#include <tgmath.h>
int f(int a, int *p) CERASTES_ENSURES(r, r == 4) { return (int)(sizeof(__typeof__(sqrt(_Generic((1 ? (void *)(0 && a) : p), int *: 1.0f, default: 1.0L))))); }
int main(void) CERASTES_ENSURES(r, r == 4) { int x = 0; return f(0, &x); }
