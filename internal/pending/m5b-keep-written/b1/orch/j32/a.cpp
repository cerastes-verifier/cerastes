int f(int);
int x;
struct P { int g(); };
int h(P p) { int b[sizeof(f(1)) / sizeof(int)] = {}; int c[sizeof(p.g())] = {}; int n = (int)sizeof(f(2)); return b[0] + c[0] + n; }
int k() { return (int)sizeof(x++); }
