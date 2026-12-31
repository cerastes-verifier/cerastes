#include <cstdio>
#define N [[no_unique_address]]
struct E { };
struct alignas(8) E8 {};
struct I { int i; };
struct A1 { char c; N alignas(8) E m; };           // an empty member with alignas(8)
struct A2 { int a[3]; N alignas(8) E m; };
struct A3 { int a[3]; N E8 m; };
struct A4 { int a[3]; char c; alignas(8) N E m; };
struct A5 { int a[3]; N alignas(8) I m; };
struct A6 : I { N alignas(8) E m; };
struct A7 { int a[3]; N alignas(8) E m; char z; };
struct A8 { N alignas(8) E m; int a[3]; char z; };
struct D0 { N int m0[2]; public: D0() {} char m1 : 7; };
struct D2 { N E m0; D2() {} D0 m1; char m2 : 7; };
struct D3 { D2 m0; D2 m1; union { int m2a; char m2b[4]; }; N alignas(8) E m3; };
struct D3b { D2 m0; D2 m1; int m2a; };
#define R(T) printf("%-4s %zu %zu\n", #T, sizeof(T), alignof(T));
int main() { R(A1) R(A2) R(A3) R(A4) R(A5) R(A6) R(A7) R(A8) R(D0) R(D2) R(D3) R(D3b)
 printf("off %zu %zu %zu\n", __builtin_offsetof(A2,m), __builtin_offsetof(A3,m), __builtin_offsetof(A7,z)); }
