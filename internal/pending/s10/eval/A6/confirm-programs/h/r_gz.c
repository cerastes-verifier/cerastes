#include <cerastes.h>
int gz[4];
int main(void) { int z = gz[0] + gz[3];
CERASTES_CHECK(z == 0);
return 0; }
