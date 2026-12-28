#include <stdlib.h>
namespace M { long cerastes_seq_any_(int); }
using namespace M;
int pick(long) [[cerastes::ensures(r, r == 2)]] { return 2; }
int pick(int) [[cerastes::ensures(r, r == 1)]] { return 1; }
int arm(void) [[cerastes::ensures(r, r == 1)]] { decltype(cerastes_seq_any_(0)) q = 0; return pick(q); }
int main() { return arm(); }
