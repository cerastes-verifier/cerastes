// Front end layout against g++-16, g++-15 and clang++-21 (all agree on every value asserted here; build with
// -std=c++20 -c).  The front end does not look into a union for the empty-subobject rule of the ABI (two subobjects of one
// type have two addresses), so it puts a second empty base at the address of the first.
struct S {};
struct In : S { char x; };
struct St { union { In v; char n; }; bool b; };
struct P1 : St, S {};
static_assert(sizeof(P1) == 3, "1 size");                   // fails: 2

// The same through an alignas empty base: the difference is 4 bytes.
struct alignas(4) A {};
struct In4 : A { int x; };
struct St4 { union { In4 v; int n; }; bool b; };
struct P2 : St4, A {};
static_assert(sizeof(P2) == 12, "2 size");                  // fails: 8

// An empty member that the ABI moved off offset 0, past the data of its class: the front end's data size does not count it,
// so a derived class puts its member over it.
struct E {};
struct D2 { [[no_unique_address]] E e; };
struct D4 : E { virtual void f(); [[no_unique_address]] D2 m1; };
struct W : D4 { int z; };
static_assert(__builtin_offsetof(W, z) == 12, "3 offset");  // fails: 8
