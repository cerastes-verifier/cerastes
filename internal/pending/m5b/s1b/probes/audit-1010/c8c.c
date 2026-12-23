#include <cerastes.h>
struct pt { int x; };
int g;
CERASTES_OWNING struct pt make(struct pt *q);
int caller(void) { struct pt a; a.x = 1; make(&a); CERASTES_CHECK(a.x == 1); return a.x; }
