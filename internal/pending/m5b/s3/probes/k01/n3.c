#include <cerastes.h>
int g(int x) CERASTES_REQUIRES(nf(x) > 0) { return 1; }
