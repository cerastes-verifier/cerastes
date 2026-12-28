#include <cerastes.h>
int g(char* p) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(bool p) CERASTES_ENSURES(r, r == 4) { return 4; }
int f() CERASTES_ENSURES(r, r == 1) { return g("ab"); }
int main() { return f(); }
