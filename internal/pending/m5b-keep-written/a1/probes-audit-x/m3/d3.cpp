struct P { int a = 2 * 8; long b = 3; }; constexpr int g(P p) { return p.a; }
int f() { constexpr int x = g(P{}) + 1; int a[g(P{}) + 5]; return x + (int)sizeof(a); }
int h() { return (int)sizeof(((int (*)[g(P{}) + 5])0)[0][0]); }
