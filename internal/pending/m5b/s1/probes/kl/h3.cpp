#include <cerastes.h>
#include "kl.h"
enum { k = KL<int> };
int f() [[cerastes::ensures(r, r == 0)]];
int f() { return k; }
