#include <algorithm>
#include <cstdio>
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
int main() {
#define R(...) std::printf("%-6s %zu %zu | %zu %zu %zu\n", #__VA_ARGS__, sizeof(__VA_ARGS__), sizeof(std::ranges::in_found_result<__VA_ARGS__>), sizeof(Mm<__VA_ARGS__>), alignof(Mm<__VA_ARGS__>), sizeof(Bi<__VA_ARGS__>));
#define Q(...) std::printf("%-6s %zu %zu | %zu %zu\n", #__VA_ARGS__, sizeof(__VA_ARGS__), sizeof(std::ranges::in_found_result<__VA_ARGS__>), sizeof(Mm<__VA_ARGS__>), alignof(Mm<__VA_ARGS__>));
R(P1) R(P1b) R(P2) R(P3) R(T1<int>) R(T1b<int>) R(T1c<int>) R(T2<int>) R(T3<int>) R(T4<int>) R(T5<int>) R(T6<int>) R(T7<int>) R(T8<int>) R(T9<int>)
Q(V2) Q(U1) Q(U2) R(A1) R(A2) R(A3) R(A4) R(AA) R(AU) R(AUP) R(M1) R(M2) R(NA) R(NAI) R(F1) R(CO) R(IL) R(NP) R(MP) R(MFP) R(EN) R(LD) R(CX) R(RR) R(AN) R(AN0) R(SM) R(FN) R(DV) R(EP) R(EV) R(CC) R(FI) R(TD) R(VEC) R(FP)
}
