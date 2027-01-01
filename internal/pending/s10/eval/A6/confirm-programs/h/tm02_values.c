#include <cerastes.h>
int g[3] = {1, 2, 3};
static const int k[3] = {1, 2, 3};
int main(void) { const char *s = "abc"; const char *t = "abc"; CERASTES_CHECK(s[0] == 'a' && s[3] == 0 && t[1] == 'b' && g[2] == 3 && k[1] == 2); CERASTES_CHECK(s[2] == 'b'); CERASTES_CHECK(k[2] == 2); CERASTES_CHECK(g[0] == 0); return 0; }
