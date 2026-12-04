// audit C-a item 2: two members of one LOCAL structure: C orders them (x before y); the statement is false in the model
#include <cerastes.h>
#include <stddef.h>
struct G { int x; int y; }; struct G gs; int gm[2][3];
int k11(void) { struct G s = {1, 2}; int *p = &s.x; int *q = &s.y; CERASTES_CHECK(!(p < q)); CERASTES_CHECK(!(q < p) && !(p <= q) && !(q <= p)); return s.x + s.y; }
