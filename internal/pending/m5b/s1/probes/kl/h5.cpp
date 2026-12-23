#include <cerastes.h>
#include "kl.h"
int f(int x) [[cerastes::requires(x == 0)]] [[cerastes::ensures(r, r == 5)]];
int f(int x) { switch (x) { case KL<int>: return 5; default: return 6; } }
