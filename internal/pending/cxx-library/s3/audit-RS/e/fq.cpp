#include <algorithm>
#include <cerastes.h>
#include <tuple>
#include <functional>
#define N [[no_unique_address]]
struct Q3 { N int i; short s; char c; int b : 4; };
struct F1 { N int i; short s; char c; char d; };
struct F2 { N int i; int j; };
struct F3 { int i = 0; int j; };
struct G1 { N F1 q; char e; };
struct G2 { N F2 q; char e; };
struct G3 { N F3 q; char e; };
struct G4 { F2 q; char e; };
struct G5 { F3 q; char e; };
struct G6 { N F2 q; int e; char z; };
struct G7 { F1 q; short e; };
struct G8 { N int q[2]; char e; };
struct G9 { N F2 q; short e; char z; };
struct Ga { char z; N F2 q; };
struct Gb { long l; N F2 q; char z; };
namespace r = std::ranges; using X2 = r::in_in_result<int*, int*>;
unsigned long a0() { return sizeof(std::ranges::in_found_result<F1>); }
unsigned long a1() { return sizeof(std::ranges::in_found_result<F2>); }
unsigned long a2() { return sizeof(std::ranges::in_found_result<F3>); }
unsigned long a3() { return sizeof(std::ranges::in_found_result<G1>); }
unsigned long a4() { return sizeof(std::ranges::in_found_result<G2>); }
unsigned long a5() { return sizeof(std::ranges::in_found_result<G3>); }
unsigned long a6() { return sizeof(std::ranges::in_found_result<G4>); }
unsigned long a7() { return sizeof(std::ranges::in_found_result<G5>); }
unsigned long a8() { return sizeof(std::ranges::in_found_result<G6>); }
unsigned long a9() { return sizeof(std::ranges::in_found_result<G7>); }
unsigned long a10() { return sizeof(std::ranges::in_found_result<G8>); }
unsigned long a11() { return sizeof(std::ranges::in_found_result<G9>); }
unsigned long a12() { return sizeof(std::ranges::in_found_result<Ga>); }
unsigned long a13() { return sizeof(std::ranges::in_found_result<Gb>); }
unsigned long a14() { return sizeof(r::in_found_result<r::in_out_result<X2, char>>); }
unsigned long a15() { return sizeof(r::in_found_result<r::in_in_result<int*, int*>>); }
unsigned long a16() { return sizeof(r::in_found_result<r::in_found_result<X2>>); }
unsigned long a17() { return sizeof(r::in_found_result<r::in_found_result<r::in_out_result<int*, int*>>>); }
unsigned long a18() { return sizeof(r::in_out_result<r::in_out_result<X2, char>, short>); }
