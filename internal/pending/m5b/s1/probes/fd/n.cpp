#include <cstdio>
struct S { int m; int a[2]; };
enum E { k = __is_same(decltype((S{1, {2, 3}}.a[1])), int &) };
int main() { int a[1 + __is_same(decltype((S{1, {2, 3}}.a[1])), int &)]; printf("%d %zu\n", (int) k, sizeof a); }
