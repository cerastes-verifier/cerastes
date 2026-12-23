#include <cerastes.h>
struct pt { int x; };
int g;
int init(pt *p);
pt a{1};
int h = init(&a);
int caller() CERASTES_REQUIRES(cerastes_owns(a)) CERASTES_ENSURES(cerastes_owns(a)) { return a.x; }
