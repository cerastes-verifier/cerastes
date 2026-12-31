#include <algorithm>
#include <cerastes.h>
#define N [[no_unique_address]]
struct B1 { };
struct Q1 { N int i; char c; int b : 4; };
struct Q2 { N int i; int b : 4; };
struct Q3 { N int i; short s; char c; int b : 4; };
struct Q4 { N Q3 q; B1 e; };
struct Q5 { N int i; short s; B1 e; };
struct Q6 { N Q3 q; char e; };
struct Q7 { N Q1 q; char e; };
struct Q8 { N long i; short s; char c; int b : 4; };
struct Q9 { N int i; char c; long b : 3; };
struct Qa { int i = 0; char c; int b : 4; };
struct Qb { int i = 0; short s; int b : 9; };
struct Qc { long i = 0; char c; short b : 3; };
struct Qd { N int m0; N short m1; char m2; int m3 : 4; };
struct Qe { N Qd m0; B1 m1; };
struct Qf { int i = 0; int : 0; char c; };
struct Qg { int i = 0; char c; int b : 24; };
struct Qh { int i = 0; int b : 17; };
struct Qi { int i = 0; char c; char b : 3; char d : 6; };
struct Qj { int i = 0; B1 e; };
struct Qk { N Qh q; B1 e; };
unsigned long a0() { return sizeof(std::ranges::in_found_result<Q1>); }
unsigned long a1() { return sizeof(std::ranges::in_found_result<Q2>); }
unsigned long a2() { return sizeof(std::ranges::in_found_result<Q3>); }
unsigned long a3() { return sizeof(std::ranges::in_found_result<Q4>); }
unsigned long a4() { return sizeof(std::ranges::in_found_result<Q5>); }
unsigned long a5() { return sizeof(std::ranges::in_found_result<Q6>); }
unsigned long a6() { return sizeof(std::ranges::in_found_result<Q7>); }
unsigned long a7() { return sizeof(std::ranges::in_found_result<Q8>); }
unsigned long a8() { return sizeof(std::ranges::in_found_result<Q9>); }
unsigned long a9() { return sizeof(std::ranges::in_found_result<Qa>); }
unsigned long a10() { return sizeof(std::ranges::in_found_result<Qb>); }
unsigned long a11() { return sizeof(std::ranges::in_found_result<Qc>); }
unsigned long a12() { return sizeof(std::ranges::in_found_result<Qd>); }
unsigned long a13() { return sizeof(std::ranges::in_found_result<Qe>); }
unsigned long a14() { return sizeof(std::ranges::in_found_result<Qf>); }
unsigned long a15() { return sizeof(std::ranges::in_found_result<Qg>); }
unsigned long a16() { return sizeof(std::ranges::in_found_result<Qh>); }
unsigned long a17() { return sizeof(std::ranges::in_found_result<Qi>); }
unsigned long a18() { return sizeof(std::ranges::in_found_result<Qj>); }
unsigned long a19() { return sizeof(std::ranges::in_found_result<Qk>); }
