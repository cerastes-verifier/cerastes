// The front end alone (no library): sizeof(K) is 12 for it and 8 for g++-16, g++-15 and clang++-21.
struct D { D() {} int i; unsigned a : 3; };
struct K { [[no_unique_address]] D d; char c; };
static_assert(sizeof(K) == 8, "8 for the compilers");
