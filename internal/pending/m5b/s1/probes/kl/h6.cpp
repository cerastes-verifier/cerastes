#include <cerastes.h>
#include "kl.h"
int f() [[cerastes::ensures(r, r == 1)]];
int f() { return (int) sizeof(char[1 + KL<int>]); }
