#include <cerastes.h>
int f(register int a __asm__("ebx")) { return 0; }
int main(void) { return f(1); }
