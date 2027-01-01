#define A 1
#pragma push_macro(" A ")
#undef A
#define A 6
#pragma pop_macro(" A ")
static_assert(A == 1, "A1 spaces: popped");
#define B 1
#pragma push_macro("B") junk
#undef B
#define B 6
#pragma pop_macro("B") junk
static_assert(B == 1, "B1 junk: popped");
#pragma push_macro("C")
#define C 6
#pragma pop_macro("C")
#ifdef C
static_assert(0, "C still defined after popping an undefined one");
#endif
#define D 1
#pragma pop_macro("D")
static_assert(D == 1, "D1 pop without push");
#define E 1
#pragma push_macro("E")
#undef E
#pragma pop_macro("E")
#ifndef E
static_assert(0, "E gone");
#endif
#define F 1
#pragma push_macro(L"F")
#undef F
#define F 6
#pragma pop_macro(L"F")
static_assert(F == 1, "F1 wide: popped");
#define G 1
#pragma push_macro(u8"G")
#undef G
#define G 6
#pragma pop_macro(u8"G")
static_assert(G == 1, "G1 u8: popped");
#define H 1
#pragma push_macro("H" "")
#undef H
#define H 6
#pragma pop_macro("H" "")
static_assert(H == 1, "H1 concatenated: popped");
#define I 1
#define NAME "I"
#pragma push_macro(NAME)
#undef I
#define I 6
#pragma pop_macro(NAME)
static_assert(I == 1, "I1 through a macro: popped");
#define J 1
#pragma GCC push_macro("J")
#undef J
#define J 6
#pragma GCC pop_macro("J")
static_assert(J == 1, "J1 GCC prefix: popped");
#define K 1
#pragma push_macro ( "K" )
#undef K
#define K 6
#pragma pop_macro ( "K" )
static_assert(K == 1, "K1 blanks outside: popped");
#define L(x) x
#pragma push_macro("L")
#undef L
#pragma pop_macro("L")
static_assert(L(1) == 1, "L1");
#define M 1
# /* */ pragma /* */ push_macro("M")
#undef M
#define M 6
#pragma pop_macro("M") // c
static_assert(M == 1, "M1 comments: popped");
int main(void) { return 0; }
