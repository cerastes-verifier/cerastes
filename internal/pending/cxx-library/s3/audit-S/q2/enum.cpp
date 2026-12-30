#include <cerastes.h>
#include <string>
#include <vector>
#include <functional>
using S = std::string;
enum E1 { e1 = sizeof(S) };
enum E2 { e2 = alignof(S) };
enum class E3 { e3 = sizeof(S) };
enum E4 : unsigned char { e4 = sizeof(S&) };
int f1(int n) { switch (n) { case alignof(S): return 1; default: return 0; } }
int f2() { char a[alignof(S)] = {}; return a[7]; }
int f3() { constexpr int k = alignof(S); return k; }
int f4() CERASTES_ENSURES(r, r == alignof(S)) { return 8; }
int f5() { const int k = sizeof(S); char a[k] = {}; return a[31]; }
int f6() { return (int)sizeof(std::vector<int>::iterator&); }
int f7() { return (int)sizeof(__gnu_cxx::__normal_iterator<int*, std::vector<int>>); }
template<> struct std::hash<E1> { long a; char b; };
int f9() { return (int)sizeof(std::hash<E1>); }
namespace std { struct mine { long a; char b; }; }
int f11() { return (int)sizeof(std::mine); }
struct Mine { long a; char b; };
template<> struct std::less<Mine> { long a; char b; char c; };
int f14() { return (int)sizeof(std::less<Mine>); }
int f15() { return (int)sizeof(std::equal_to<Mine>); }
int f16() { struct Loc { int a; }; return (int)sizeof(std::pair<Loc, char>); }
int f18() { return (int)sizeof(std::pair<decltype([] { return 0; }), long>); }
int f19() { int k = 0; char c = 0; return (int)sizeof(std::pair<decltype([k, c] { return k + c; }), char>); }
int f20() { return (int)sizeof(std::pair<enum Tiny : char, long>); }
