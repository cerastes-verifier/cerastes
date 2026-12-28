#define CAT(a, b) a##b
namespace CAT(cera, stes) { int string(const void*); }
namespace Z { using namespace CAT(cera, stes); }
int pick(bool) [[cerastes::ensures(r, r == 1)]];
int pick(int) [[cerastes::ensures(r, r == 2)]];
int arm(void) [[cerastes::ensures(r, r == 1)]] { decltype(Z::string("a")) q = 0; return pick(q); }
