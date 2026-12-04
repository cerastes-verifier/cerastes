// audit C-a item 2: two members of a structure behind a parameter
#include <cerastes.h>
#include <stddef.h>
struct G { int x; int y; }; struct G gs; int gm[2][3];
int k11(struct G *s) CERASTES_REQUIRES(cerastes_owns(*s)) CERASTES_ENSURES(r, cerastes_owns(*s)) { int *p = &s->x; int *q = &s->y; CERASTES_CHECK(!(p < q)); return *p + 0 * *q; }
