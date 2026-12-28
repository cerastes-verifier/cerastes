#include <cerastes.h>
#include <stdatomic.h>
#ifdef INT32_MAX
int main(void) CERASTES_ENSURES(r, r == 1) { return 1; }
#else
int main(void) CERASTES_ENSURES(r, r == 2) { return 2; }
#endif
