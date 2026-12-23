#include <cerastes.h>
struct pt { int x; void bump(); };
int caller() { pt a{1}; a.bump(); CERASTES_CHECK(a.x == 1); return a.x; }
