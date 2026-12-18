#include <cerastes.h>
#include <stddef.h>
const char *g(const char *p = "abc") CERASTES_REQUIRES(cerastes_string(p)) CERASTES_ENSURES(r, cerastes_string(p) && r == p) { return p; }
int f() { const char *a = g(); const char *b = g(); const char *c = g("abc"); CERASTES_CHECK(a == c); return 0; }
