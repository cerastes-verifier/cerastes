#include <cerastes.h>
#include <stdlib.h>
int fb(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n)) { int *m = (int *)malloc(sizeof(int)); if (m == NULL) { return 0; } *m = 1; p[1] = *m; free(m); return 1; }
int fbw(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n)) { int *m = (int *)malloc(sizeof(int)); if (m == NULL) { return 0; } *m = 1; p[0] = *m; free(m); return 1; } /* W L4 */
