#include <stdlib.h>
struct B { typedef int T0; };
namespace N {
typedef struct cerastes_seq_tag_ Q;
struct cerastes_seq_tag_ { int a; int b; };
extern int whole[sizeof(cerastes_seq_tag_)];
int arm(void) [[cerastes::ensures(r, r == 1)]] { return __is_same(Q, cerastes_seq_tag_) ? 2 : 1; }
}
int main() { return N::arm(); }
