#include <initializer_list>
#include <cstddef>
struct E0 {};
struct B0 { volatile int i; char c; };
struct X0 : B0 { char x; };
struct Y0 { [[no_unique_address]] B0 b; char x; };
struct M0 { B0 b; char x; }; struct Q0 : M0 { char y; };
struct B1 { const int i = 1; char c; };
struct X1 : B1 { char x; };
struct Y1 { [[no_unique_address]] B1 b; char x; };
struct M1 { B1 b; char x; }; struct Q1 : M1 { char y; };
struct B2 { const int i; char c; };
struct X2 : B2 { char x; };
struct Y2 { [[no_unique_address]] B2 b; char x; };
struct M2 { B2 b; char x; }; struct Q2 : M2 { char y; };
struct B3 { mutable int i; char c; };
struct X3 : B3 { char x; };
struct Y3 { [[no_unique_address]] B3 b; char x; };
struct M3 { B3 b; char x; }; struct Q3 : M3 { char y; };
struct B4 { int i; const char c; };
struct X4 : B4 { char x; };
struct Y4 { [[no_unique_address]] B4 b; char x; };
struct M4 { B4 b; char x; }; struct Q4 : M4 { char y; };
struct B5 { int i; volatile char c; };
struct X5 : B5 { char x; };
struct Y5 { [[no_unique_address]] B5 b; char x; };
struct M5 { B5 b; char x; }; struct Q5 : M5 { char y; };
struct B6 { int i; char c; static constexpr int k = 3; };
struct X6 : B6 { char x; };
struct Y6 { [[no_unique_address]] B6 b; char x; };
struct M6 { B6 b; char x; }; struct Q6 : M6 { char y; };
struct B7 { int i; char c; operator int() const { return 1; } };
struct X7 : B7 { char x; };
struct Y7 { [[no_unique_address]] B7 b; char x; };
struct M7 { B7 b; char x; }; struct Q7 : M7 { char y; };
struct B8 { int i; char c; template<class U> void g(); };
struct X8 : B8 { char x; };
struct Y8 { [[no_unique_address]] B8 b; char x; };
struct M8 { B8 b; char x; }; struct Q8 : M8 { char y; };
struct B9 { int i; char c; template<class U> operator U(); };
struct X9 : B9 { char x; };
struct Y9 { [[no_unique_address]] B9 b; char x; };
struct M9 { B9 b; char x; }; struct Q9 : M9 { char y; };
template<class Z> struct TB10 { int i; char c; TB10() requires true = default; }; using B10 = TB10<int>;
struct X10 : B10 { char x; };
struct Y10 { [[no_unique_address]] B10 b; char x; };
struct M10 { B10 b; char x; }; struct Q10 : M10 { char y; };
struct B11 { int i; char c; consteval B11(int) {}  B11() = default; };
struct X11 : B11 { char x; };
struct Y11 { [[no_unique_address]] B11 b; char x; };
struct M11 { B11 b; char x; }; struct Q11 : M11 { char y; };
struct B12 { int i; char c; explicit(false) B12(int, int);  };
struct X12 : B12 { char x; };
struct Y12 { [[no_unique_address]] B12 b; char x; };
struct M12 { B12 b; char x; }; struct Q12 : M12 { char y; };
struct B13 { int i; char c; explicit B13() = default; };
struct X13 : B13 { char x; };
struct Y13 { [[no_unique_address]] B13 b; char x; };
struct M13 { B13 b; char x; }; struct Q13 : M13 { char y; };
//? X0
//? Y0
//? Q0
//? X1
//? Y1
//? Q1
//? X2
//? Y2
//? Q2
//? X3
//? Y3
//? Q3
//? X4
//? Y4
//? Q4
//? X5
//? Y5
//? Q5
//? X6
//? Y6
//? Q6
//? X7
//? Y7
//? Q7
//? X8
//? Y8
//? Q8
//? X9
//? Y9
//? Q9
//? X10
//? Y10
//? Q10
//? X11
//? Y11
//? Q11
//? X12
//? Y12
//? Q12
//? X13
//? Y13
//? Q13
