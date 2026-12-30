#include <cerastes.h>
struct S { int x; int y; };
int k0(void) { struct S s; s.x = 0; s.y = 0; const int *p = &s.x; int *q = &s.y; int r = p < q; CERASTES_CHECK(r == 1); return r; }
int k1(void) { struct S s; s.x = 0; s.y = 0; const int *p = &s.x; const int *q = &s.y; int r = p < q; CERASTES_CHECK(r == 1); return r; }
int k2(void) { const struct S s = {1, 2}; const int *p = &s.x; const int *q = &s.y; int r = p < q; CERASTES_CHECK(r == 0); return r; }
int main(void) { return 0; }
