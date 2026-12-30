#include <initializer_list>
#include <cstddef>
template<class Z> struct TB0 { int i; char c; TB0() requires false {} TB0() = default; }; using B0 = TB0<int>;
struct X0 : B0 { char x; };
struct M0 { B0 b; char x; }; struct Q0 : M0 { char y; };
template<class Z> struct TB1 { int i; char c; TB1() requires false {} }; using B1 = TB1<int>;
struct X1 : B1 { char x; };
struct M1 { B1 b; char x; }; struct Q1 : M1 { char y; };
template<class Z> struct TB2 { int i; char c; TB2() requires true {} }; using B2 = TB2<int>;
struct X2 : B2 { char x; };
struct M2 { B2 b; char x; }; struct Q2 : M2 { char y; };
template<class Z> struct TB3 { int i; char c; TB3(int) requires false {} }; using B3 = TB3<int>;
struct X3 : B3 { char x; };
struct M3 { B3 b; char x; }; struct Q3 : M3 { char y; };
template<class Z> struct TB4 { int i; char c; TB4(int) requires false {} TB4() = default; }; using B4 = TB4<int>;
struct X4 : B4 { char x; };
struct M4 { B4 b; char x; }; struct Q4 : M4 { char y; };
template<class Z> struct TB5 { int i; char c; TB5(const TB5&) requires false {} TB5(const TB5&) = default; TB5() = default; }; using B5 = TB5<int>;
struct X5 : B5 { char x; };
struct M5 { B5 b; char x; }; struct Q5 : M5 { char y; };
template<class Z> struct TB6 { int i; char c; TB6(const TB6&) requires false {} }; using B6 = TB6<int>;
struct X6 : B6 { char x; };
struct M6 { B6 b; char x; }; struct Q6 : M6 { char y; };
template<class Z> struct TB7 { int i; char c; TB7(const TB7&) requires true = default; TB7(const TB7&) {} TB7() = default; }; using B7 = TB7<int>;
struct X7 : B7 { char x; };
struct M7 { B7 b; char x; }; struct Q7 : M7 { char y; };
template<class Z> struct TB8 { int i; char c; TB8& operator=(const TB8&) requires false { return *this; } }; using B8 = TB8<int>;
struct X8 : B8 { char x; };
struct M8 { B8 b; char x; }; struct Q8 : M8 { char y; };
template<class Z> struct TB9 { int i; char c; TB9& operator=(const TB9&) requires true { return *this; } }; using B9 = TB9<int>;
struct X9 : B9 { char x; };
struct M9 { B9 b; char x; }; struct Q9 : M9 { char y; };
template<class Z> struct TB10 { int i; char c; TB10& operator=(const TB10&) requires true = default; TB10& operator=(const TB10&) { return *this; } }; using B10 = TB10<int>;
struct X10 : B10 { char x; };
struct M10 { B10 b; char x; }; struct Q10 : M10 { char y; };
template<class Z> struct TB11 { int i; char c; TB11() requires true = default; TB11() {} }; using B11 = TB11<int>;
struct X11 : B11 { char x; };
struct M11 { B11 b; char x; }; struct Q11 : M11 { char y; };
template<class Z> struct TB12 { int i; char c; TB12() requires false = default; TB12() {} }; using B12 = TB12<int>;
struct X12 : B12 { char x; };
struct M12 { B12 b; char x; }; struct Q12 : M12 { char y; };
template<class Z> struct TB13 { int i; char c; ~TB13() requires true = default; ~TB13() requires false {} }; using B13 = TB13<int>;
struct X13 : B13 { char x; };
struct M13 { B13 b; char x; }; struct Q13 : M13 { char y; };
template<class Z> struct TB14 { int i; char c; ~TB14() requires false = default; ~TB14() requires true {} }; using B14 = TB14<int>;
struct X14 : B14 { char x; };
struct M14 { B14 b; char x; }; struct Q14 : M14 { char y; };
template<class Z> struct TB15 { int i; char c; ~TB15() requires true {} ~TB15() = default; }; using B15 = TB15<int>;
struct X15 : B15 { char x; };
struct M15 { B15 b; char x; }; struct Q15 : M15 { char y; };
template<class Z> struct TB16 { int i; char c; ~TB16() requires true {} ~TB16() {} }; using B16 = TB16<int>;
struct X16 : B16 { char x; };
struct M16 { B16 b; char x; }; struct Q16 : M16 { char y; };
template<class Z> struct TB17 { int i; char c; ~TB17() {} }; using B17 = TB17<int>;
struct X17 : B17 { char x; };
struct M17 { B17 b; char x; }; struct Q17 : M17 { char y; };
template<class Z> struct TB19 { int i; char c; explicit TB19(int) requires true {} ~TB19() requires true = default; ~TB19() {} }; using B19 = TB19<int>;
struct X19 : B19 { char x; };
struct M19 { B19 b; char x; }; struct Q19 : M19 { char y; };
template<class Z> struct TB20 { int i; char c; ~TB20() = delete; }; using B20 = TB20<int>;
struct X20 : B20 { char x; };
struct M20 { B20 b; char x; }; struct Q20 : M20 { char y; };
template<class Z> struct TB21 { int i; char c; ~TB21() requires true = delete; ~TB21() {} }; using B21 = TB21<int>;
struct X21 : B21 { char x; };
struct M21 { B21 b; char x; }; struct Q21 : M21 { char y; };
//? X0
//? Q0
//? X1
//? Q1
//? X2
//? Q2
//? X3
//? Q3
//? X4
//? Q4
//? X5
//? Q5
//? X6
//? Q6
//? X7
//? Q7
//? X8
//? Q8
//? X9
//? Q9
//? X10
//? Q10
//? X11
//? Q11
//? X12
//? Q12
//? X13
//? Q13
//? X14
//? Q14
//? X15
//? Q15
//? X16
//? Q16
//? X17
//? Q17
//? X19
//? Q19
//? X20
//? Q20
//? X21
//? Q21
