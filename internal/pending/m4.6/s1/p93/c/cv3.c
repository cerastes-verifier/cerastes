#include <cerastes.h>
void take(void *p) CERASTES_REQUIRES(true);
void take_c(const void *p) CERASTES_REQUIRES(true);
void g(const char *c) { take_c(c); }
