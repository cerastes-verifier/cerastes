#include <cerastes.h>
#include <cstddef>
#include <string>
#include <vector>
#include <utility>
#include <tuple>
#include <limits>
#include <type_traits>
using S = std::string;
int f01() { return (int)sizeof(S[4]); }
int f02() { return (int)alignof(S[2]); }
int f03(S* p) { return (int)sizeof(*p); }
int f04(S* p) { return (int)sizeof(p[0]); }
int f05() { return (int)sizeof(S*); }
long f06(S* p, S* q) { return q - p; }
S* f07(S* p) { return p + 1; }
int f08() { return (int)__datasizeof(S); }
using PCL = std::pair<char, long>; int f09() { return (int)offsetof(PCL, second); }
int f10() { return (int)__builtin_offsetof(PCL, second); }
int f11() { alignas(S) char buf[32] = {}; return buf[0]; }
struct alignas(S) Al { char c; };
int f13() { return (int)sizeof(Al); }
int f14() { char* p = new char[sizeof(S)]; delete[] p; return 0; }
template<int N> struct Tmpl { char c[N]; };
int f16() { return (int)sizeof(Tmpl<sizeof(S)>); }
template<std::size_t N> int tf() { return (int)N; }
int f18() { return tf<sizeof(S)>(); }
const int k1 = sizeof(S);
int f20() { return k1; }
constexpr int k2 = alignof(S);
int f22() { return k2; }
int arr[sizeof(S)];
int f24() { return (int)sizeof(arr); }
int f25() { return (int)sizeof(std::vector<S>::value_type); }
int f26() { return (int)sizeof(sizeof(S)); }
int f27() { return noexcept(sizeof(S)) ? 1 : 0; }
int f28(int n = sizeof(S)) { return n; }
enum class Ec : int { v = alignof(S) };
int f30() { return (int)Ec::v; }
int f31() { return (int)__alignof__(S); }
int f32() { return (int)alignof(S&); }
template<class T> concept Big = sizeof(T) > 16;
int f34() { return Big<S> ? 1 : 0; }
template<class T> int sz() { return (int)sizeof(T); }
int f36() { return sz<S>(); }
template<class T> struct Sz { static constexpr int v = sizeof(T); enum { e = sizeof(T) }; };
int f38() { return Sz<S>::v; }
int f39() { return Sz<S>::e; }
struct Holder { S* p; char c[sizeof(S)]; };
int f41() { return (int)sizeof(Holder); }
int f42() { return (int)sizeof(S) * 2; }
int f43(S* p) { return (int)((char*)(p + 1) - (char*)p); }
int f44() { return (int)sizeof(S const volatile); }
int f45() { return (int)sizeof(S&&); }
int f46() { typedef S T3[3]; return (int)sizeof(T3); }
int f47() { return (int)sizeof(S (*)[2]); }
int f48(S (*p)[2]) { return (int)sizeof(*p); }
int f49() { return (int)sizeof(std::tuple_element_t<0, std::tuple<S, int>>); }
int f50() { return (int)sizeof(decltype(S())); }
int f51() { return (int)sizeof(decltype(std::declval<S>())); }
int f52() { return (int)sizeof(S()); }
int f53() { return (int)alignof(decltype(*(S*)nullptr)); }
int f54() { return (int)sizeof(std::pair<S, S>::first_type); }
int f55() { return (int)std::alignment_of<S>::value; }
int f56() { return (int)std::alignment_of_v<S>; }
int f57() { return (int)std::tuple_size<std::pair<S, int>>::value; }
int f58() { return std::is_same_v<std::size_t, unsigned long> ? 1 : 0; }
int f59() { return (int)sizeof(std::size_t); }
int f60() { return (int)std::numeric_limits<std::string::size_type>::digits; }
int f61() { static_assert(sizeof(S) >= 24); return 0; }
int f62(S** pp) { return (int)sizeof(**pp); }
int f63() { return (int)sizeof(S::value_type); }
int f64() { return (int)sizeof(int S::*); }
int f65() { return (int)sizeof(void (S::*)()); }
int f66() { return (int)sizeof(std::aligned_storage_t<sizeof(S), alignof(S)>); }
int f67() { return (int)sizeof(typename std::conditional<(sizeof(S) > 24), char, long>::type); }
int f68() { return (int)sizeof(std::conditional_t<(sizeof(S) > 24), char, long>); }
int f69() { int n = 3; return (int)sizeof(char[n][sizeof(S)]); }
int f70() { return (int)sizeof(struct Fwd*) + (int)sizeof(std::pair<int, int>[2][3]); }
int f71() { return 0; }
int f72() { return (int)_Alignof(S); }
int f73() { return (int)sizeof(std::string::npos); }
int f74() { return (int)sizeof(__typeof__(S)); }
int f75(S* p) { return (int)sizeof(__typeof__(*p)); }
int f76(S* p) { return (int)sizeof(decltype(*p)); }
int f77(S* p) { return (int)sizeof(decltype(p->size())); }
int f78() { return (int)sizeof(S) == 32 ? (int)sizeof(char[sizeof(S) == 32 ? 1 : 2]) : 0; }
