#include <stdlib.h>
namespace N {
struct cerastes_seq_tag_* mk(int);
struct cerastes_seq_tag_ { int a; };
int pick(cerastes_seq_tag_* p) [[cerastes::ensures(r, r == 2)]] { return 2; }
int pick(bool b) [[cerastes::ensures(r, r == 1)]] { return 1; }
int arm(void) [[cerastes::ensures(r, r == 1)]] { decltype(mk(0)) q = nullptr; return pick(q); }
}
int main() { return N::arm(); }
