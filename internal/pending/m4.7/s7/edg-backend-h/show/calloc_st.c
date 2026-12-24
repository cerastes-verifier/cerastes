#include <stdio.h>
#include <string.h>
typedef __SIZE_TYPE__ size_t;
void *malloc(size_t);
static __attribute__((noinline, used)) void *calloc(size_t a, size_t b) { (void)a; (void)b; puts("the program's calloc ran"); return 0; }
__attribute__((noinline)) static int *zeros(size_t n) { int *p = malloc(n); if (p) memset(p, 0, n); return p; }
int main(void) { void *(*volatile f)(size_t, size_t) = calloc; f(1, 1); int *p = zeros(64); printf("zeros = %p (not null is right)\n", (void *)p); return p ? 0 : 1; }
