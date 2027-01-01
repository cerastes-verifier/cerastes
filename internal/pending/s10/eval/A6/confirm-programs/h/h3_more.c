#include <cerastes.h>
extern int x;
int x = 4;
extern int x;
static int y;
static int y = 6;
static int y;
int z;
int z;
int main(void) { CERASTES_CHECK(x == 4 && y == 6 && z == 0);
CERASTES_CHECK(y == 0);
return 0; }
