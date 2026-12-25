#include "h.h"
int down(int k) { if (k > 0) return down(k - 1); return 0; }
