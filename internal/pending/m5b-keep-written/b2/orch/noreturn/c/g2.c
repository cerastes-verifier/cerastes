#include <cerastes.h>
__attribute__((noreturn)) void ex(int);
void ey(int);
int f(void) CERASTES_ENSURES(r, r == 1) { return _Generic(&ex, __typeof__(&ey): 1, default: 2); }
