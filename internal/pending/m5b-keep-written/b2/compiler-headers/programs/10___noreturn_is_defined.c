#include <cerastes.h>
#include <stdnoreturn.h>
#ifdef __noreturn_is_defined
int main(void) CERASTES_ENSURES(r, r == 1) { return 1; }
#else
int main(void) CERASTES_ENSURES(r, r == 2) { return 2; }
#endif
