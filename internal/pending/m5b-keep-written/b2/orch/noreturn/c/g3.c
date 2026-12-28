#include <cerastes.h>
__attribute__((noreturn)) void ex(int);
void ey(int);
int f(void) CERASTES_ENSURES(r, r == 1) { return __builtin_types_compatible_p(__typeof__(&ex), __typeof__(&ey)) ? 1 : 2; }
