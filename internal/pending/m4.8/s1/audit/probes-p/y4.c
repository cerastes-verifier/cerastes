#include <cerastes.h>
struct S { int x; int y; };
int c0(void) { struct S s; char *p = (char *)&s.x; char *q = (char *)&s.y; int r = p < q; return r; }
int main(void) { return 0; }
