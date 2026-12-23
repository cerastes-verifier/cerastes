#include <cerastes.h>
struct pt { int x; };
int g;
void touch(struct pt *p) CERASTES_DECREASES(1);
int caller(void) { struct pt a; a.x = 1; touch(&a); CERASTES_CHECK(a.x == 1); return a.x; }
