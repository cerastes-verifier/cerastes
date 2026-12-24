#include <cerastes.h>
int main(void) { static int a __asm__("other") = 1; a = 2; CERASTES_CHECK(a == 2); return 0; }
