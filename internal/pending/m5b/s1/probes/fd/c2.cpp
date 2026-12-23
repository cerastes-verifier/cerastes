#include <cerastes.h>
struct S { int m; int a[2]; };
int f() [[cerastes::ensures(r, r == 8)]];
int f() { int a[1 + __is_same(decltype((S{1, {2, 3}}.a[1])), int &)]; a[0] = 0; return (int) sizeof(a); }
