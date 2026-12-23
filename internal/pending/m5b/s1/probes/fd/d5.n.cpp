#include <cstdio>
struct S { int m; int a[2]; };
int f() ;
int f() { typedef char T[1 + __is_same(decltype((S{1, {2, 3}}.a[1])), int &)]; T a = {0}; return (int) sizeof(a); }
int main() { printf("native %d\n", f()); }
