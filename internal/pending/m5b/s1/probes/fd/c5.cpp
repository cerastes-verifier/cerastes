#include <cerastes.h>
struct S { int m; int a[2]; };
int f() [[cerastes::ensures(r, r == 4)]];
int f() { return (int) sizeof(decltype(__is_same(decltype((S{1, {2, 3}}.a[1])), int &) ? 1 : 1)); }
