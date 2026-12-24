#include <cerastes.h>
int f(void) { static int s_x; s_x = 1; return s_x; }
int g(void) { extern int s_alias __asm__("s_x.0"); return s_alias; }
