#include <cerastes.h>
struct S { int m; int a[2]; };
int f() [[cerastes::ensures(r, r == 2)]];
int f() { using T = char[1 + __is_same(decltype((S{1, {2, 3}}.a[1])), int &)]; return (int) sizeof(T); }
