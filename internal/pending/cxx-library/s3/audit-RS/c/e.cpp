#include <cstdio>
#include <tuple>
#include <algorithm>
#include <optional>
#include <functional>
#include <memory>
#include <set>
#include <queue>
#include <ranges>
#define N [[no_unique_address]]
struct E { };
struct D1 : E { N E m0; char c; };
struct D1n { D1n() {} N E a; N E b; char c; };
struct D1m : E { N E m0; short c; };
struct D1i : E { N E m0; };
struct K1 { D1 d; }; 
struct K2 { N D1 d; char x; };
struct K3 { E e; N D1 d; };
struct K4 : E { E e; N D1 d; };
struct K5 : E { char c; N D1 d; };
struct K6 { E e; N D1n d; };
struct K7 { E e; N D1n d; char z; };
struct K8 { N E e; N D1n d; char z; };
struct K9 { N D1i e; char z; };
struct Ka { E a[2]; N D1n d; char z; };
struct Kb : E { E e; N D1 d; char z; };
struct Kc : D1 { char z; }; struct Kd : D1n { char z; };
namespace r = std::ranges;
using L = std::less<>;
using T2 = std::tuple<L, L>;
using T3 = std::tuple<L, L, char>;
using T3b = std::tuple<char, L, L>;
#define R(...) printf("%-60s %zu %zu\n", #__VA_ARGS__, sizeof(__VA_ARGS__), alignof(__VA_ARGS__));
int main() { R(D1) R(D1n) R(D1m) R(D1i) R(K1) R(K2) R(K3) R(K4) R(K5) R(K6) R(K7) R(K8) R(K9) R(Ka) R(Kb) R(Kc) R(Kd)
 R(T2) R(T3) R(T3b) R(r::in_found_result<T2>) R(r::in_found_result<T3>) R(r::in_found_result<T3b>) R(r::in_in_result<L,T2>) R(r::in_in_result<L,T3>) R(r::in_in_result<L,T3b>) R(r::in_in_result<T3,T3>) R(r::in_in_result<T3,L>)
 R(std::tuple<L,T2>) R(std::tuple<L,T3>) R(std::tuple<T3,L>) R(std::tuple<T3,char>) R(std::tuple<T2,char>) R(std::tuple<T2,L>) R(std::tuple<T3b,L>) R(std::tuple<L, T3b>) R(std::tuple<L,char,T3>) R(r::in_in_out_result<L,T3,char>) R(r::in_in_out_result<L,T3b,char>) R(r::in_in_out_result<T3b,T3b,char>)
 R(std::pair<L,T3>) R(std::pair<T3,L>) R(std::optional<T3>) R(r::in_found_result<std::pair<L,L>>) R(r::in_in_result<std::pair<L,char>,L>) R(r::in_in_result<L,std::pair<L,char>>) R(r::in_in_result<std::pair<char,L>,std::pair<L,char>>)
 R(r::in_out_result<std::set<int,L>, L>) R(r::in_out_result<L,std::set<int,L>>) R(r::in_in_result<std::unique_ptr<int,std::default_delete<int>>, std::default_delete<int>>) R(r::in_in_result<std::default_delete<int>,std::unique_ptr<int,std::default_delete<int>>>)
 R(r::in_in_out_result<L,L,char>) R(r::in_in_out_result<L,L,L>) R(r::in_in_out_result<L,char,L>) R(r::in_in_out_result<L,L,T3>) R(r::in_in_out_result<L,L,T3b>) R(r::in_in_out_result<L,T3b,L>) R(r::in_in_out_result<T3,L,L>) R(r::in_in_out_result<T3b,L,L>)
 R(std::tuple<L,L,L,char>) R(std::tuple<std::tuple<L,L,char>,L,L>) R(std::tuple<L,std::tuple<L,char,L>,L>) R(std::tuple<L,std::pair<L,char>,L>) R(std::tuple<std::pair<char,L>,L,L>) R(r::in_in_result<std::tuple<L,std::pair<char,L>>,char>)
 R(r::in_in_result<std::tuple<std::pair<char,L>,L>,char>) R(r::in_in_result<std::tuple<L,L,int>,char>) R(r::in_in_result<std::tuple<int,L,L>,char>) R(r::in_in_result<std::tuple<L,int,L>,char>) }
