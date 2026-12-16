#include <cstring>
#include <string.h>
#include <cerastes.h>
int f(const char *s) CERASTES_REQUIRES(cerastes_reads_range(s, 1)) CERASTES_ENSURES(__r, cerastes_reads_range(s, 1) && __r == 0);
int f(const char *s) { return (int)strlen(s); }
