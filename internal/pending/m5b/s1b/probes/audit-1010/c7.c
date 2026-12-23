#include <cerastes.h>
struct pt { int x; };
int g;
#include <stddef.h>
#include <stdlib.h>
CERASTES_OWNING int *make(struct pt *q);
int caller(void) { struct pt a; a.x = 1; CERASTES_OWNING int *p = make(&a); CERASTES_CHECK(a.x == 1); if (p != NULL) { free(p); } return a.x; }
