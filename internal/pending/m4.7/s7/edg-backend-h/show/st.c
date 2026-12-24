#include <stdio.h>
static __attribute__((noinline, used)) int memmove(int x) { puts("the program's memmove ran"); return x; }
__attribute__((noinline)) static void shift(int *a, int n) { for (int i = 0; i < n; ++i) { a[i] = a[i + 1]; } }
int main(void) { int a[65]; for (int i = 0; i < 65; ++i) a[i] = i + 1; int (*volatile f)(int) = memmove; f(3); shift(a, 64); printf("a[0] = %d (2 is right)\n", a[0]); return a[0] == 2 ? 0 : 1; }
