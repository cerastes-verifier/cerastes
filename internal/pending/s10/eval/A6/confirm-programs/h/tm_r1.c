#include <cerastes.h>
int g[3] = {1, 2, 3};
static const int k[3] = {1, 2, 3};
int main(void) { const char *s = "abc"; const char *t = "abc"; const char *e = ""; int z = s[0] - t[0] + s[3] + e[0] + g[0] + g[2] + k[0] + k[2];
CERASTES_CHECK(z == 8);
CERASTES_CHECK(0 == 1);
return 0; }
