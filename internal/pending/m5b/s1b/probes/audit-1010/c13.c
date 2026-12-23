#include <cerastes.h>
struct pt { int x; };
int g;
int caller(void) { void touch(struct pt *p); struct pt a; a.x = 1; touch(&a); CERASTES_CHECK(a.x == 1); return a.x; }
