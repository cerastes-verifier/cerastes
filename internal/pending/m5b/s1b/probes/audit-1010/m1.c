#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct pt { int x; };
CERASTES_OWNING int *make(void);
CERASTES_OWNING int *make(void), *other(struct pt *q);
int caller(void) { struct pt a; a.x = 1; CERASTES_OWNING int *p = other(&a); CERASTES_CHECK(a.x == 1); if (p != NULL) { free(p); } return a.x; }
