#include <stdlib.h>
#include "early3.h"
enum { A = ARM };
#include <vlibc/stdlib.h>
int arm(void) [[cerastes::ensures(r, r == 1)]] { return A; }
int main(void) { return arm(); }
