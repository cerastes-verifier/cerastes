#include <cerastes.h>
int main(void) { int a __asm__("ebx") = 1; CERASTES_CHECK(a == 1); return 0; }
