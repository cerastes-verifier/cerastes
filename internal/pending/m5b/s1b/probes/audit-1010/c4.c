#include <cerastes.h>
struct pt { int x; };
int g;
void touch(struct pt **pp);
int caller(void) { struct pt a; struct pt *q = &a; a.x = 1; touch(&q); CERASTES_CHECK(a.x == 1); return a.x; }
