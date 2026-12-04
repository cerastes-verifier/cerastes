// audit C-a item 6: old(&p[1]), C++ spelling (the Subscript form: check.cpp's old rule names the Add and Sub forms)
#include <cerastes.h>
int *o4(int *p, int n) CERASTES_REQUIRES(cerastes::owns_range(p, n) && n > 1) CERASTES_ENSURES(r, cerastes::owns_range(p, n) && r == cerastes::old(&p[1])) { (void)n; return p + 1; }
