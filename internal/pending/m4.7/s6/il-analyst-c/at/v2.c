#include <cerastes.h>
void asm_out(void) { static int s_asm_out; __asm__("" : "=m"(s_asm_out)); }
