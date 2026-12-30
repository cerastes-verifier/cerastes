#include <cerastes.h>
#include <utility>
#include <algorithm>
#include <optional>
#include <tuple>
#include <list>
#include <variant>
#include <memory>
#include <any>
using R1 = std::ranges::in_found_result<int>;
using R2 = std::ranges::in_found_result<R1>;
struct Arr { R2 a[2]; };
struct Arr2 { R2 a[2][3]; };
typedef R2 TR2; typedef const TR2 CTR2;
struct Td { CTR2 a; };
struct Tda { typedef TR2 X[2]; X a; };
struct Bas : TR2 { int q; };
struct BasM { Bas b; };
struct VBas : virtual Arr { int q; };
struct Anon { union { R2 r; int k; }; };
struct Anon2 { struct { R2 r; } s; };
union Un { R2 r; int k; };
struct St { static R2 r; int k; };
struct Pt { R2* p; R2& r; R2 (*f)(R2); R2 Pt::* m; };
template<class T> struct Tm { T t; };
template<class T> struct Tm2 : Tm<Tm<T>> { };
template<class T> struct Buf { unsigned char b[sizeof(T)]; };
template<class T> struct BufE { enum : unsigned char { n = sizeof(T) }; unsigned char b[n]; };
template<class T> struct Ot { struct In { unsigned char b[sizeof(T)]; }; };
template<class T, bool = (sizeof(T) > 8)> struct Sel { char c; }; template<class T> struct Sel<T, true> { long l; };
template<class T> struct SelU { Sel<T> s; };
template<class T> struct Bf { int a : sizeof(T); int b : 24; };
struct NuaU { [[no_unique_address]] R1 a; [[no_unique_address]] char b; };
unsigned long a1() { return sizeof(std::pair<Arr, char>); }
unsigned long a2() { return sizeof(std::pair<Arr2, char>); }
unsigned long a3() { return sizeof(std::pair<Td, char>); }
unsigned long a4() { return sizeof(std::pair<Tda, char>); }
unsigned long a5() { return sizeof(std::pair<Bas, char>); }
unsigned long a6() { return sizeof(std::pair<BasM, char>); }
unsigned long a7() { return sizeof(std::pair<VBas, char>); }
unsigned long a8() { return sizeof(std::pair<Anon, char>); }
unsigned long a9() { return sizeof(std::pair<Anon2, char>); }
unsigned long a10() { return sizeof(std::pair<Un, char>); }
unsigned long a11() { return sizeof(std::pair<St, char>); }
unsigned long a12() { return sizeof(std::pair<Pt, char>); }
unsigned long a13() { return sizeof(std::pair<Tm2<R2>, char>); }
unsigned long a14() { return sizeof(std::pair<Buf<R2>, char>); }
unsigned long a15() { return sizeof(std::pair<BufE<R2>, char>); }
unsigned long a16() { return sizeof(std::pair<Ot<R2>::In, char>); }
unsigned long a17() { return sizeof(std::pair<SelU<R2>, char>); }
unsigned long a18() { return sizeof(std::pair<Bf<R2>, char>); }
unsigned long a19() { return sizeof(std::pair<NuaU, char>); }
unsigned long a20() { return sizeof(std::optional<std::tuple<std::pair<char, R2>, int>>); }
unsigned long a21() { return sizeof(std::list<R2>); }
unsigned long a22() { return alignof(std::optional<R2>&); }
unsigned long a23() { return sizeof(std::variant<R2, char>); }
unsigned long a24() { return sizeof(std::unique_ptr<R2>); }
unsigned long a25() { return sizeof(std::pair<R2*, char>); }
unsigned long a26() { return sizeof(std::pair<Tm<const volatile R2>, char>); }
