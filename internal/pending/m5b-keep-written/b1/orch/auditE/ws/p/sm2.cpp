#include <cerastes.h>
struct S { char c; int m; };
unsigned long h() CERASTES_ENSURES(r, r == 4) { return sizeof S::m; }
