#include <cerastes.h>
template <int N> struct Flag { friend constexpr int adl(Flag<N>); };
template <int N> struct Set { friend constexpr int adl(Flag<N>) { return N; } };
template <class T, int = adl(T{})> constexpr int probe(int) { return 1; }
template <class T> constexpr int probe(...) { return 0; }
int g() CERASTES_ENSURES(r, r == 1) { CERASTES_CHECK(sizeof(Set<0>) > 0); enum { e = probe<Flag<0>>(0) }; return e; }
