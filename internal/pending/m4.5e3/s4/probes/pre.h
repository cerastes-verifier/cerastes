#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool pos_at(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] > 0; }
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool div_ok(int i, const int *a, int n) { return !(0 <= i && i < n) || 100 / a[i] >= 0; }
CERASTES_PURE bool old_pos(int i, const int *a, int n) { return !(0 <= i && i < n) || cerastes_old(a[i]) > 0; }
CERASTES_PURE bool same(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] == b[i]; }
