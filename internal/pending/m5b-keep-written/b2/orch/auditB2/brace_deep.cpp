#include <cerastes.h>
struct P { int i; char c; }; struct PP { P p; int k; }; struct PD { int x; int y; };
int g(PP p, long k) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(PD p, int k) CERASTES_ENSURES(r, r == 4) { return 4; }
int f() CERASTES_ENSURES(r, r == 1) { return g({{{1}}}, 1); }
int main() { return f(); }
