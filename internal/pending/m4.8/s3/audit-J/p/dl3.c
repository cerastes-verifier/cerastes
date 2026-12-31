#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct two { char a[4]; char b[4]; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ng(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 0; }
void g(int *p, int z, const int *w)
    CERASTES_REQUIRES(cerastes_owns_block(p) && cerastes_reads_range(w, 2))
    CERASTES_ENSURES(cerastes_reads_range(w, 2) && (cerastes_forall(nn, w, p == NULL ? 1 : 2) || z > 0))
{
  free(p);
}
int main(void) { return 0; }
