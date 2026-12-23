#include <cerastes.h>
#include <stdlib.h>

int cmp(const void *a, const void *b) { (void)a; (void)b; return 0; }
int main(void) { int a[3] = {3, 1, 2}; qsort(a, 3, sizeof(int), cmp); return a[0]; }
