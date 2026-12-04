// audit C-a item 6: old(p < q), C++ spelling
#include <cerastes.h>
int o3(int *p, int *q) CERASTES_REQUIRES(cerastes::live(p) && cerastes::live(q)) CERASTES_ENSURES(r, cerastes::live(p) && cerastes::live(q) && (r == 1) == cerastes::old(p < q)) { (void)p; (void)q; return 0; }
