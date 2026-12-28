#include <stdlib.h>
#define MID(a, b, c) b
MID([[,
namespace cerastes { int string(const void*); }
, ]])
namespace Z { MID([[, using namespace cerastes; , ]]) }
int pick(bool) [[cerastes::ensures(r, r == 1)]] { return 1; }
int pick(int) [[cerastes::ensures(r, r == 2)]] { return 2; }
int arm(void) [[cerastes::ensures(r, r == 1)]] { decltype(Z::string("a")) q = 0; return pick(q); }
int main() { return arm(); }
