#include <cerastes.h>
int f(void) { static int s_used __attribute__((used)); s_used = 1; return s_used; }
