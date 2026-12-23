#include <cerastes.h>
struct pt { int x; };
int g;
[[noreturn]] void die(struct pt *p);
int caller(void) { struct pt a; a.x = 1; die(&a); CERASTES_CHECK(a.x == 2); return a.x; }
