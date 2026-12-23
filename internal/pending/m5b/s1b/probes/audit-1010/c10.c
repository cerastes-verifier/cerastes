#include <cerastes.h>
struct pt { int x; };
int g;
void touch(int *p CERASTES_OWNING, struct pt *q);
void touch(int *p, struct pt *q);
int caller(int *p CERASTES_OWNING) { struct pt a; a.x = 1; touch(p, &a); CERASTES_CHECK(a.x == 1); return a.x; }
