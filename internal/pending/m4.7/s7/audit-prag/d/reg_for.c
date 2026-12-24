#include <cerastes.h>
int main(void) { int s = 0; for (register int a asm("ebx") = 0; a < 1; ++a) { s = 1; } return 0; }
