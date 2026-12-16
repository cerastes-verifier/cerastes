#include <cerastes.h>
void take(void *p) CERASTES_REQUIRES(true);
void take_c(const void *p) CERASTES_REQUIRES(true);
void g(char *c) { take(static_cast<void *>(c)); }
