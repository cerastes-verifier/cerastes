#include <cerastes.h>
int f(void) { static int s_sec __attribute__((section("by_name"))); s_sec = 1; return s_sec; }
