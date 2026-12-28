#include <cerastes.h>
char g(char* p) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(bool p) CERASTES_ENSURES(r, r == 4) { return 4; }
inline auto h(int k) { return g("ab"); }
int f() CERASTES_ENSURES(r, r == 1) { char b[sizeof(h(1))] = {}; return (int)sizeof(b); }
int main() { return f(); }
