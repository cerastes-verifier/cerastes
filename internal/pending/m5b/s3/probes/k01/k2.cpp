#include <cerastes.h>
template <int N> struct Flag { friend constexpr int adl(Flag<N>); };
template <int N> struct Set { friend constexpr int adl(Flag<N>) { return N; } };
int f(int x) CERASTES_REQUIRES(sizeof(Set<0>) > 0) CERASTES_ENSURES(r, r == x);
template <class T, int = adl(T{})> constexpr int probe(int) { return 1; }
template <class T> constexpr int probe(...) { return 0; }
int g() CERASTES_ENSURES(r, r == 1) { return sizeof(char[1 + probe<Flag<0>>(0)]) - 1; }
