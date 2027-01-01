#include <cerastes.h>
struct S { int a; int b[2]; };
struct S gs = {1, {2, 3}};
static struct S ss;
int gz[4];
int main(void) { struct S l = {4, {5, 6}}; struct S m = l; static int st[2]; int z = gs.a + gs.b[1] + ss.a + ss.b[1] + gz[0] + gz[3] + l.b[0] + m.b[1] + st[1];
CERASTES_CHECK(z == 15);
CERASTES_CHECK(0 == 1);
return 0; }
