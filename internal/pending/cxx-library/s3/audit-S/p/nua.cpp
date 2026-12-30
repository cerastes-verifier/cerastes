#include <cstdio>
struct L { long l; char c; };
struct E {};
struct A { [[no_unique_address]] L in; bool found; };
struct B { [[no_unique_address]] A in; bool found; };
struct A2 { [[no_unique_address]] long in; bool found; };
struct B2 { [[no_unique_address]] A2 in; bool found; };
struct A3 { long in; [[no_unique_address]] E e; bool found; };
struct B3 { [[no_unique_address]] A3 in; bool found; };
struct B3b : A3 { bool found; };
struct B2b : A2 { bool found; };
struct A4 { long in; [[no_unique_address]] char c; };
struct B4b : A4 { bool found; };
int main() { std::printf("A %zu B %zu A2 %zu B2 %zu A3 %zu B3 %zu B3b %zu B2b %zu B4b %zu\n", sizeof(A), sizeof(B), sizeof(A2), sizeof(B2), sizeof(A3), sizeof(B3), sizeof(B3b), sizeof(B2b), sizeof(B4b)); }
