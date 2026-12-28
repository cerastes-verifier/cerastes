#include <cerastes.h>
struct S { int m; };
int f() CERASTES_ENSURES(r, r == 1) { S s = {1}; decltype(__extension__ s.m) y = s.m; y = 5; return s.m; }
int main() { return f(); }
