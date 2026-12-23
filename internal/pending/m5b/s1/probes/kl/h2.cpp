#include <cerastes.h>
#include "kl.h"
int f() [[cerastes::ensures(r, r == 0)]];
int f() { return KL<int> ? 1 : 0; }
