#include <cerastes.h>
char g[1] = "";
int main(void) { char a[4] = "abc"; char b[] = "abc"; char u[8] = "ab"; const char *e = ""; const char *f = ""; int z = a[3] + b[3] + u[7] + u[0] - a[0] + e[0] + f[0] + g[0];
CERASTES_CHECK(z == 0);
CERASTES_CHECK(0 == 1);
return 0; }
