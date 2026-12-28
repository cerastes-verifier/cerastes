struct P { int a = 2 * 8; long b = 3; };
int f() { constexpr int x = P{.b = 2}.a + 1; return x; }
