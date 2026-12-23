#include <cerastes.h>
struct pt { int x; };
int init(pt *p);
int caller() { pt a{1}; static int s = init(&a); CERASTES_CHECK(a.x == 1); return a.x; }
