#include <cerastes.h>
struct S { int m; int a[2]; };
int f(int x) [[cerastes::requires(x == 1)]] [[cerastes::ensures(r, r == 5)]];
int f(int x) { switch (x) { case __is_same(decltype((S{1, {2, 3}}.a[1])), int &): return 5; default: return 6; } }
