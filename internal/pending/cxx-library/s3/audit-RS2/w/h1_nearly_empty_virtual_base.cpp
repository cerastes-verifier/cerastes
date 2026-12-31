// compilers 16, the front end 24: a virtual base whose only member is an empty [[no_unique_address]] one is "nearly empty" for g++ and clang
#include <cerastes.h>
#include <utility>
struct I {};
struct V { [[no_unique_address]] I i; virtual ~V(); };
struct N : virtual V { long m; };
int f() CERASTES_ENSURES(r, r == 24 + 8) { return (int)sizeof(std::pair<N, char>); }
