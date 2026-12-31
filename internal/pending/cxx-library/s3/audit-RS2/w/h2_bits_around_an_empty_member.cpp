// g++ and the front end 4, clang 8: an empty [[no_unique_address]] member between two bit-fields
#include <cerastes.h>
#include <utility>
class E { public: E() {} };
struct G { int a : 27; [[no_unique_address]] E e; char b : 4; };
int f() CERASTES_ENSURES(r, r == 4 + 4) { return (int)sizeof(std::pair<G, char>); }
