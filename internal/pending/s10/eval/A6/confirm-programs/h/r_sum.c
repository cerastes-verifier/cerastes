#include <cerastes.h>
struct S { int a; int b[2]; };
struct S gs = {1, {2, 3}};
int main(void) { int z = gs.a + gs.b[1];
CERASTES_CHECK(z == 4);
return 0; }
