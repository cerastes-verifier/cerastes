#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
unop gt[2];
unop *gp = gt;
void run(void) CERASTES_REQUIRES(cerastes_reads(gp) && gp != NULL && cerastes_reads_range(gp, 2)) CERASTES_ENSURES(cerastes_reads(gp));
static int f(int x) { return x; }
int main(void) { return f(1); }
