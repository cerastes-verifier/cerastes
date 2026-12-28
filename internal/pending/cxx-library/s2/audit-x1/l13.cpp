#include <cstdlib>
#ifndef __CERASTES__
#line 5 "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/third_party/vlibc/include/vlibc/cstdlib"
#endif
namespace N {
typedef struct cerastes_seq_tag_* P;
struct cerastes_seq_tag_ { int a; };
long pk(cerastes_seq_tag_* p);
int pk(bool b);
int pick(long) [[cerastes::ensures(r, r == 2)]] { return 2; }
int pick(int) [[cerastes::ensures(r, r == 1)]] { return 1; }
int arm(void) [[cerastes::ensures(r, r == 1)]] { decltype(pk(P())) q = 0; return pick(q); }
}
int main() { return N::arm(); }
