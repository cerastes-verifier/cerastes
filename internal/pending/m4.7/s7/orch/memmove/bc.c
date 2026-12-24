#include <stdio.h>
#include <string.h>
int bcmp(int x) { return x; }
__attribute__((noinline)) int differ(const char *p, const char *q, int n) { return memcmp(p, q, (unsigned long)n) != 0; }
int main(void) { char a[40] = "same text here"; char b[40] = "same text here"; b[20] = 1; int r = bcmp(0); int d = differ(a, b, 40); int e = differ(a, a, 40); printf("%d %d %d (0 1 0 is right)\n", r, d, e); return d == 1 && e == 0 ? 0 : 1; }
