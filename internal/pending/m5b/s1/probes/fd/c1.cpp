#include <cerastes.h>
struct S { int m; int a[2]; };
enum E { k = __is_same(decltype((S{1, {2, 3}}.a[1])), int &) };
int f() [[cerastes::ensures(r, r == 1)]];
int f() { return k; }
