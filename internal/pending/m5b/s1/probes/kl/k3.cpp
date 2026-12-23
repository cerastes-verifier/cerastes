#include <cerastes.h>
template<class U> concept KL = requires(U a) { requires [] { return sizeof(decltype(a)) > 0; }(); };
enum { k = KL<int> };
int f() [[cerastes::ensures(r, r == 0)]];
int f() { return k; }
