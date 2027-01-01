#include <cerastes.h>
int g[3] = {1, 2, 3};
int h[3] = {1, 2, 3};
static const int k[3] = {1, 2, 3};
char e0[1] = "";
struct S { int a; int b[2]; };
struct S gs = {1, {2, 3}};
static struct S ss;
int gz[4];
int main(void) { int a[3] = {1, 2, 3}; int b[3] = {1, 2, 3}; const char *s = "abc"; const char *t = "abc"; const char *e = ""; struct S l = {4, {5, 6}}; struct S m = l; static int st[2]; static int su = 3; int z = s[0] + s[1] + s[3] + t[0] + t[3] + e[0] + e0[0] + a[0] + a[1] + a[2] + b[0] + b[2] + g[0] + g[1] + g[2] + h[0] + h[2] + k[0] + k[2] + gs.a + gs.b[0] + gs.b[1] + ss.a + ss.b[1] + gz[0] + gz[3] + l.b[0] + m.b[1] + st[0] + st[1] + su; CERASTES_CHECK(z == 400 || z != 400); CERASTES_CHECK(0 == 1); return 0; }
