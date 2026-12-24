#include <stdio.h>
int wcslen(int x) { puts("the program's wcslen ran"); return x; }
__attribute__((noinline)) unsigned long len(const int *s) { unsigned long n = 0; while (s[n] != 0) ++n; return n; }
int main(void) { int a[4] = {1, 2, 3, 0}; unsigned long n = len(a); printf("len = %lu (3 is right)\n", n); return n == 3 ? 0 : 1; }
