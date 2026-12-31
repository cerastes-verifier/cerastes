#include <cerastes.h>
struct S { int a[2]; int b; };
int first(S s) { return s.a[0]; }
int f() { int v = first(S{{1, 2}, 3}); return v; }
