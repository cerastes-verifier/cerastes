#include <cerastes.h>
struct pt { int x; };
int g;
void touch(struct pt s CERASTES_OWNING, struct pt *q);
int caller(void) { struct pt a; a.x = 1; touch(a, &a); CERASTES_CHECK(a.x == 1); return a.x; }
