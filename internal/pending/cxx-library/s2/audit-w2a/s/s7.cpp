#define _GLIBCXX_STDLIB_H 1
#include <vlibc/stdlib.h>
#undef _GLIBCXX_STDLIB_H
#include <stdlib.h>
namespace cerastes { int string(const void*); }
int pick(bool) [[cerastes::ensures(r, r == 1)]] { return 1; }
int pick(int) [[cerastes::ensures(r, r == 2)]] { return 2; }
int arm(void) [[cerastes::ensures(r, r == 1)]] { decltype(cerastes::string("a")) q = 0; return pick(q); }
int main() { return arm(); }
