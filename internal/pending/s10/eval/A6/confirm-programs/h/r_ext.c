#include <cerastes.h>
extern int x;
int x = 4;
extern int x;
int main(void) { CERASTES_CHECK(x == 4);
return 0; }
