// g++ 12, clang and the front end 8: a constrained defaulted destructor beside a user-provided one
#include <cerastes.h>
#include <utility>
template<class Z> struct T { int i; char c; ~T() requires true = default; ~T() {} };
struct X : T<int> { char x; };
int f() CERASTES_ENSURES(r, r == 8 + 4) { return (int)sizeof(std::pair<X, char>); }
