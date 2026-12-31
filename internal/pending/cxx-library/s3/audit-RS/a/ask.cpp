#include <algorithm>
#include <cerastes.h>
#define N [[no_unique_address]]
struct NPB { NPB() {} int i; char c; };
struct P1 { int i; char c; private: int : 3; };
struct P1b { int i; char c; protected: int : 0; };
struct P2 { int i; char c : 4; int : 3; };
struct P3 { int i; char c : 12; };
template<class T> struct T1 { int i; char c; ~T1() requires (sizeof(T) > 100) {} ~T1() = default; };
template<class T> struct T1b { int i; char c; T1b() requires (sizeof(T) > 100) {} T1b() = default; };
template<class T> struct T1c { int i; char c; T1c() requires (sizeof(T) > 100) {} };
template<class T> struct T2 { T i; char c; T2() = default; };
template<class T> struct T3 { T i; char c; T3(const T3&) = delete; };
template<class T> struct T4 { T i; char c; T4(); }; template<class T> T4<T>::T4() = default;
template<class T> struct T5 { T i; char c; template<class U> T5(U) requires (sizeof(U) > 1000) {} };
template<class T> struct T6 { T i; char c; T6& operator=(const T6&) = default; };
template<class T> struct T7 { T i; char c; ~T7(); }; template<class T> T7<T>::~T7() = default;
template<class T> struct T8 { T i; char c; template<class U> T8& operator=(U) { return *this; } };
template<class T> struct T9 { T i; char c; template<class U> T9(U) = delete; };
struct V1 { virtual void f() = 0; int i; char c; };
struct VB { int i; char c; }; struct V2 : virtual VB { char d; };
union U1 { int i; char c[5]; };
union U2 { NPB n; char c[9]; U2() {} };
struct A1 { alignas(8) int i; char c; };
struct alignas(16) A2 { int i; char c; };
struct __attribute__((packed, aligned(8))) A3 { int i; char c; };
struct __attribute__((packed)) A4 { int i; char c; };
struct AA { struct { int i; char c; }; };
struct AU { union { struct { int i; char c; }; long l; }; char d; };
struct AUP { private: union { int i; }; char c; };
struct M1 { mutable int i; volatile char c; };
struct M2 { int i; char c; char z[0]; };
struct M3 { int i; char c; char z[]; };
struct NA { int i; char c; N int a[2]; char d; };
struct NAI { N int i; char c; };
struct F1 { int i; char c; friend struct F2; using X = int; struct In {}; enum { q }; };
struct CO { int i; char c; operator int() const; explicit operator bool(); };
struct IL { int i; char c = 1; };
struct NP { decltype(nullptr) p; char c; };
struct MP { int VB::* m; char c; };
struct MFP { void (VB::*m)(); char c; };
struct EN { enum class E : char { a } e; int i; char c; };
struct LD { long double d; char c; };
struct CX { _Complex float d; char c; };
struct RR { int&& r; char c; };
struct AN { NPB a[2]; char c; };
struct AN0 { NPB a[0]; int i; char c; };
struct SM { int i; char c; static NPB s; static inline VB t{}; };
struct FN { int i; char c; bool operator==(const FN&) const = default; auto operator<=>(const FN&) const = default; };
struct DV { int i; char c; void* operator new(unsigned long); };
struct E0 {}; struct EP : private E0 { int i; char c; }; struct EV : virtual E0 { int i; char c; };
struct CC { const int i; const char c; };
struct FI { int i; char c; void f() &; template<class T> void g(); };
typedef struct { int i; char c; } TD;
struct VEC { int v __attribute__((vector_size(16))); char c; };
struct FP { void (*f)(int); char c; };
template<class T> struct Mm { N T d; char c; };
template<class T> struct Bs : T { char zz; };
template<class T> struct Bi : T { int zz : 3; };
unsigned long f0() { return sizeof(std::ranges::in_found_result<P1>); }
unsigned long f1() { return sizeof(std::ranges::in_found_result<P1b>); }
unsigned long f2() { return sizeof(std::ranges::in_found_result<P2>); }
unsigned long f3() { return sizeof(std::ranges::in_found_result<P3>); }
unsigned long f4() { return sizeof(std::ranges::in_found_result<T1<int>>); }
unsigned long f5() { return sizeof(std::ranges::in_found_result<T1b<int>>); }
unsigned long f6() { return sizeof(std::ranges::in_found_result<T1c<int>>); }
unsigned long f7() { return sizeof(std::ranges::in_found_result<T2<int>>); }
unsigned long f8() { return sizeof(std::ranges::in_found_result<T3<int>>); }
unsigned long f9() { return sizeof(std::ranges::in_found_result<T4<int>>); }
unsigned long f10() { return sizeof(std::ranges::in_found_result<T5<int>>); }
unsigned long f11() { return sizeof(std::ranges::in_found_result<T6<int>>); }
unsigned long f12() { return sizeof(std::ranges::in_found_result<T7<int>>); }
unsigned long f13() { return sizeof(std::ranges::in_found_result<T8<int>>); }
unsigned long f14() { return sizeof(std::ranges::in_found_result<T9<int>>); }
unsigned long f15() { return sizeof(std::ranges::in_found_result<V2>); }
unsigned long f16() { return sizeof(std::ranges::in_found_result<U1>); }
unsigned long f17() { return sizeof(std::ranges::in_found_result<U2>); }
unsigned long f18() { return sizeof(std::ranges::in_found_result<A1>); }
unsigned long f19() { return sizeof(std::ranges::in_found_result<A2>); }
unsigned long f20() { return sizeof(std::ranges::in_found_result<A3>); }
unsigned long f21() { return sizeof(std::ranges::in_found_result<A4>); }
unsigned long f22() { return sizeof(std::ranges::in_found_result<AA>); }
unsigned long f23() { return sizeof(std::ranges::in_found_result<AU>); }
unsigned long f24() { return sizeof(std::ranges::in_found_result<AUP>); }
unsigned long f25() { return sizeof(std::ranges::in_found_result<M1>); }
unsigned long f26() { return sizeof(std::ranges::in_found_result<M2>); }
unsigned long f27() { return sizeof(std::ranges::in_found_result<NA>); }
unsigned long f28() { return sizeof(std::ranges::in_found_result<NAI>); }
unsigned long f29() { return sizeof(std::ranges::in_found_result<F1>); }
unsigned long f30() { return sizeof(std::ranges::in_found_result<CO>); }
unsigned long f31() { return sizeof(std::ranges::in_found_result<IL>); }
unsigned long f32() { return sizeof(std::ranges::in_found_result<NP>); }
unsigned long f33() { return sizeof(std::ranges::in_found_result<MP>); }
unsigned long f34() { return sizeof(std::ranges::in_found_result<MFP>); }
unsigned long f35() { return sizeof(std::ranges::in_found_result<EN>); }
unsigned long f36() { return sizeof(std::ranges::in_found_result<LD>); }
unsigned long f37() { return sizeof(std::ranges::in_found_result<CX>); }
unsigned long f38() { return sizeof(std::ranges::in_found_result<RR>); }
unsigned long f39() { return sizeof(std::ranges::in_found_result<AN>); }
unsigned long f40() { return sizeof(std::ranges::in_found_result<AN0>); }
unsigned long f41() { return sizeof(std::ranges::in_found_result<SM>); }
unsigned long f42() { return sizeof(std::ranges::in_found_result<FN>); }
unsigned long f43() { return sizeof(std::ranges::in_found_result<DV>); }
unsigned long f44() { return sizeof(std::ranges::in_found_result<EP>); }
unsigned long f45() { return sizeof(std::ranges::in_found_result<EV>); }
unsigned long f46() { return sizeof(std::ranges::in_found_result<CC>); }
unsigned long f47() { return sizeof(std::ranges::in_found_result<FI>); }
unsigned long f48() { return sizeof(std::ranges::in_found_result<TD>); }
unsigned long f49() { return sizeof(std::ranges::in_found_result<VEC>); }
unsigned long f50() { return sizeof(std::ranges::in_found_result<FP>); }
unsigned long f51() { return sizeof(std::ranges::in_found_result<M3>); }
