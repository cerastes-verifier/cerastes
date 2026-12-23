#include <cerastes.h>
struct pt { int x; };
int g;
[[cerastes::pure]] int val(int x);
int caller(int x) CERASTES_ENSURES(val(x) == val(x)) { return 0; }
