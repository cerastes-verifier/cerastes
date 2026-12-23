#include <cerastes.h>
#include "kl.h"
int f() [[cerastes::ensures(r, r == 1)]];
int f() { int a[1 + KL<int>]; a[0] = 1; return (int) (sizeof(a) / sizeof(int)); }
