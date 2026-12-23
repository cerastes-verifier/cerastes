#include <cerastes.h>
struct pt { int x; pt &operator+=(int d); };
int caller() { pt a{1}; a += 1; CERASTES_CHECK(a.x == 1); return a.x; }
