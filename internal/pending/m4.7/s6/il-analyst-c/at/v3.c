#include <cerastes.h>
int f(void) { static int s_lab __asm__("by_name"); s_lab = 1; return s_lab; }
