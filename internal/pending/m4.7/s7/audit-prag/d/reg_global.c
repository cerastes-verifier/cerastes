#include <cerastes.h>
register int g __asm__("r12");
int main(void) { g = 1; CERASTES_CHECK(g == 1); return 0; }
