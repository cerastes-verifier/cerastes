#include <algorithm>
#include <cstdio>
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
#define R(...) printf("%-10s %zu %zu\n", #__VA_ARGS__, sizeof(__VA_ARGS__), sizeof(std::ranges::in_found_result<__VA_ARGS__>));
#define LIST R(F1) R(F2) R(F3) R(G1) R(G2) R(G3) R(G4) R(G5) R(G6) R(G7) R(G8) R(G9) R(Ga) R(Gb)
int main() { LIST
 namespace r = std::ranges;
 using X2 = r::in_in_result<int*, int*>;
#define P(...) printf("%-100s %zu\n", #__VA_ARGS__, sizeof(__VA_ARGS__));
 P(r::in_found_result<r::in_out_result<X2, char>>)
 P(r::in_found_result<r::in_in_result<int*, int*>>)
 P(r::in_found_result<r::in_found_result<X2>>)
 P(r::in_found_result<r::in_found_result<r::in_out_result<int*, int*>>>)
 P(r::in_out_result<r::in_out_result<X2, char>, short>)
}
