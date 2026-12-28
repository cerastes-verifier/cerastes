#ifdef __CERASTES__
#include <cerastes.h>
#endif
#include <stdlib.h>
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
