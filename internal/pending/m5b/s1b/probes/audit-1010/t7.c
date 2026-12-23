#include <cerastes.h>
struct pt { int x; };
CERASTES_OWNING CERASTES_REF_TO_UNINIT int *mk(struct pt *q);
int f(void) { struct pt a; a.x = 1; int *p = mk(&a); CERASTES_CHECK(a.x == 1); return a.x; }
