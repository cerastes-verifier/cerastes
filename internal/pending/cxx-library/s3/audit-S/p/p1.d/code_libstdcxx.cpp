#include <cerastes.h>
#include <string>
#include <utility>
#include <tuple>
#include <algorithm>
struct P { int i; char c; };
struct Q { [[no_unique_address]] P p; char d; };
struct E {};
struct NE { [[no_unique_address]] E e; };
struct NE2 { [[no_unique_address]] E e; [[no_unique_address]] E f; };
long long f0() CERASTES_ENSURES(r, r == 32) { return (long long)sizeof(std::string); }
long long f1() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::string); }
long long f2() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::pair<int, char>); }
long long f3() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::pair<int, char>); }
long long f4() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::pair<Q, char>); }
long long f5() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::pair<Q, char>); }
long long f6() CERASTES_ENSURES(r, r == 12) { return (long long)sizeof(std::pair<P, char>); }
long long f7() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::pair<P, char>); }
long long f8() CERASTES_ENSURES(r, r == 12) { return (long long)sizeof(std::ranges::in_found_result<P>); }
long long f9() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::ranges::in_found_result<P>); }
long long f10() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::ranges::in_found_result<P*>); }
long long f11() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::ranges::in_found_result<P*>); }
long long f12() CERASTES_ENSURES(r, r == 12) { return (long long)sizeof(std::ranges::in_in_result<P, char>); }
long long f13() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::ranges::in_in_result<P, char>); }
long long f14() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::ranges::min_max_result<P>); }
long long f15() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::ranges::min_max_result<P>); }
long long f16() CERASTES_ENSURES(r, r == 1) { return (long long)sizeof(std::tuple<NE, char>); }
long long f17() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::tuple<NE, char>); }
long long f18() CERASTES_ENSURES(r, r == 1) { return (long long)sizeof(std::tuple<E, char>); }
long long f19() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::tuple<E, char>); }
long long f20() CERASTES_ENSURES(r, r == 2) { return (long long)sizeof(std::tuple<E, E>); }
long long f21() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::tuple<E, E>); }
long long f22() CERASTES_ENSURES(r, r == 3) { return (long long)sizeof(std::tuple<E, E, E, char>); }
long long f23() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::tuple<E, E, E, char>); }
long long f24() CERASTES_ENSURES(r, r == 2) { return (long long)sizeof(std::pair<E, E>); }
long long f25() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::pair<E, E>); }
long long f26() CERASTES_ENSURES(r, r == 2) { return (long long)sizeof(std::tuple<NE2, char>); }
long long f27() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::tuple<NE2, char>); }
long long f28() CERASTES_ENSURES(r, r == 2) { return (long long)sizeof(std::ranges::in_in_result<E, E>); }
long long f29() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::ranges::in_in_result<E, E>); }
long long f30() CERASTES_ENSURES(r, r == 3) { return (long long)sizeof(std::ranges::in_in_result<NE2, E>); }
long long f31() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::ranges::in_in_result<NE2, E>); }
long long f32() CERASTES_ENSURES(r, r == 1) { return (long long)(__is_empty(NE)); }
long long f33() CERASTES_ENSURES(r, r == 1) { return (long long)(__is_empty(NE2)); }
