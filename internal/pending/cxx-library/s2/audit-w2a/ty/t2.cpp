#include <stdlib.h>
namespace N {
int arm(void) [[cerastes::ensures(r, r == 1)]]
{
  struct cerastes_seq_tag_* p = nullptr;
  return p == nullptr ? 1 : 2;
}
}
int cerastes_seq_any_(int x) [[cerastes::ensures(r, r == x)]] { return x; }
int main() { return N::arm(); }
