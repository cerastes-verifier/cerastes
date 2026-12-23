#include <cerastes.h>
#include "kl.h"
int f(int x) [[cerastes::requires(KL<int>)]] [[cerastes::ensures(r, r == 5)]];
int f(int x) { return x; }
