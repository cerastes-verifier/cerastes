#include <cerastes.h>
struct S { int a; int b[2]; };
int main(void) { struct S l = {4, {5, 6}}; struct S m = l; static int st[2]; int z = l.b[0] + m.b[1] + st[1];
CERASTES_CHECK(z == 11);
return 0; }
