// Front end layout against g++-16, g++-15 and clang++-21 (all three agree on every value asserted here; build with
// -std=c++20 -c).  The stock front end fails the assertions marked "fails".
#include <stddef.h>
#define N [[no_unique_address]]

// 1. A [[no_unique_address]] member whose class ends in a bit-field narrower than its type: the data size is taken as
//    offset + sizeof(the bit-field's declared type).  compute_dsize, il.c.
struct D { D() {} int i; unsigned a : 3; };
struct K { N D d; char c; };
static_assert(sizeof(K) == 8, "1 size");                    // fails: 12
static_assert(offsetof(K, c) == 5, "1 offset");             // fails: 8

// 2. The same member holding only base classes: the data size is taken as the last base's offset + its sizeof.
struct P { P() {} int i; char c; };
struct Q : P {};
struct L { N Q q; char x; };
static_assert(sizeof(L) == 8, "2 size");                    // fails: 12

// 3. Two [[no_unique_address]] members of one empty union type are given one address.
union U {};
struct V { N U a; N U b; };
static_assert(sizeof(V) == 2, "3 size");                    // fails: 1

// 4. A class with a defaulted copy constructor and protected members is taken for a POD for the purpose of layout: its
//    tail padding is not reused when it is a base.
struct R { R(const R&) = default; protected: short s; char c; };
struct T : private R { bool b; };
static_assert(sizeof(T) == 4, "4 size");                    // fails: 6
