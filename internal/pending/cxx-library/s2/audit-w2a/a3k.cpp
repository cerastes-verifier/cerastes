#define _STDLIB_H 1
#define _GLIBCXX_STDLIB_H 1
#include <stdlib.h>
#undef _STDLIB_H
#undef _GLIBCXX_STDLIB_H
namespace M { int labs(int x); }
using namespace M;
int pick(int) [[cerastes::ensures(r, r == 2)]] { return 2; }
int pick(long) [[cerastes::ensures(r, r == 1)]] { return 1; }
int arm(void) [[cerastes::ensures(r, r == 1)]] { decltype(labs(1L)) q = 0; return pick(q); }
#include <string>
int main() { return arm(); }
