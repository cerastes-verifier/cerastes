#include <cerastes.h>
struct pt { int x; };
int g;
void touch(void *v CERASTES_OWNING, struct pt *q);
int caller(void) { struct pt a; a.x = 1; touch((void *)0, &a); CERASTES_CHECK(a.x == 1); return a.x; }
