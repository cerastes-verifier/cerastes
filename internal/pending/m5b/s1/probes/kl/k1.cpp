#include <cerastes.h>
template<class U> concept KL = requires(U a) { requires [] { return sizeof(decltype(a)) > 0; }(); };
int f(int x) [[cerastes::requires(KL<int>)]] [[cerastes::ensures(r, r == 5)]];
int f(int x) { return x; }
