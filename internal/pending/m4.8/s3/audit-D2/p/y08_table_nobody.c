#include <cerastes.h>
static const int K[3] = {1, 2, 3};
void c11(void) CERASTES_REQUIRES(K[0] == 1);
void f(void) { c11(); }
