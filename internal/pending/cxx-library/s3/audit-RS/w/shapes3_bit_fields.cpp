#include <algorithm>
#include <cstdio>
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
#define R(...) printf("%-10s %zu %zu\n", #__VA_ARGS__, sizeof(__VA_ARGS__), sizeof(std::ranges::in_found_result<__VA_ARGS__>));
#define LIST R(Q1) R(Q2) R(Q3) R(Q4) R(Q5) R(Q6) R(Q7) R(Q8) R(Q9) R(Qa) R(Qb) R(Qc) R(Qd) R(Qe) R(Qf) R(Qg) R(Qh) R(Qi) R(Qj) R(Qk)
int main() { LIST }
