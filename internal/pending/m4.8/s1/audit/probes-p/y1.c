#include <cerastes.h>
struct S { int x; int y; };
int v0(void) { struct S s; void *p = &s.x; void *q = &s.y; int r = p < q; return r; }
int main(void) { return 0; }
