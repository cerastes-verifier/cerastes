#define N [[no_unique_address]]
struct B1 { };
struct Q3 { N int i; short s; char c; int b : 4; };
struct Q6 { N Q3 q; char e; };
struct Q4 { N Q3 q; B1 e; };
struct Q3s { N int i; short s; char c; char b : 4; };
struct Q6s { N Q3s q; char e; };
struct Q3u { Q3u() {} int i; short s; char c; int b : 4; };
struct Q6u { N Q3u q; char e; };
struct Q6b : Q3u { char e; };
struct Q1u { Q1u() {} int i; char c; int b : 4; };
struct Q7u { N Q1u q; char e; };
struct Q7b : Q1u { char e; };
template<int> struct V;
#ifdef PR
#include <cstdio>
#define T(X,m) printf(#X " %zu off %zu\n", sizeof(X), __builtin_offsetof(X, m));
int main() { T(Q6,e) T(Q4,e) T(Q6s,e) T(Q6u,e) T(Q6b,e) T(Q7u,e) T(Q7b,e) }
#else
#define T(X,m) V<sizeof(X)*100 + __builtin_offsetof(X, m)> X##_v;
T(Q6,e) T(Q4,e) T(Q6s,e) T(Q6u,e) T(Q6b,e) T(Q7u,e) T(Q7b,e)
#endif
