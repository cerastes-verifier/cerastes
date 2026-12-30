#include <cerastes.h>
struct S { int x; int y; };
int c0(void) { struct S s; int *p = (int *)&s; int *q = &s.y; int r = p < q; CERASTES_CHECK(r == 0); return r; }
int main(void) { return 0; }
