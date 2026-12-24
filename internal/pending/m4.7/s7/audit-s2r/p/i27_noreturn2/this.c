#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
[[noreturn]] inline void stop(void) CERASTES_REQUIRES(true) { exit(0); }
int main(void) { int k = 1; if (k == 2) { stop(); } return 0; }
