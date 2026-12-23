#include <cstdio>
struct S { int m; int a[2]; };
int f() ;
int f() { using T = char[1 + __is_same(decltype((S{1, {2, 3}}.a[1])), int &)]; return (int) sizeof(T); }
int main() { printf("native %d\n", f()); }
