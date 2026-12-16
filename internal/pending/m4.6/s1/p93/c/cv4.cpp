#include <cerastes.h>
void take(void *p) CERASTES_REQUIRES(true);
void take_c(const void *p) CERASTES_REQUIRES(true);
int g(void *v) { char *d = static_cast<char *>(v); return d == 0; }
