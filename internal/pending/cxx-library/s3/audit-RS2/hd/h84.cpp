#include <initializer_list>
#include <cstddef>
struct E0 {};
struct B84 { signed char a; int i : 3; char c; };
struct X84 : B84 { char x; };
struct Y84 { [[no_unique_address]] B84 b; char x; };
struct M84 { B84 b; char x; }; struct Q84 : M84 { char y; };
struct B85 { int i; short s : 9; char c; };
struct X85 : B85 { char x; };
struct Y85 { [[no_unique_address]] B85 b; char x; };
struct M85 { B85 b; char x; }; struct Q85 : M85 { char y; };
template<class Z> struct TB86 { int i; char c; ~TB86() requires true = default; ~TB86() {} }; using B86 = TB86<int>;
struct X86 : B86 { char x; };
struct Y86 { [[no_unique_address]] B86 b; char x; };
struct M86 { B86 b; char x; }; struct Q86 : M86 { char y; };
template<class Z> struct TB87 { int i; char c; ~TB87() requires false = default; ~TB87() {} }; using B87 = TB87<int>;
struct X87 : B87 { char x; };
struct Y87 { [[no_unique_address]] B87 b; char x; };
struct M87 { B87 b; char x; }; struct Q87 : M87 { char y; };
template<class Z> struct TB88 { int i; char c; ~TB88() requires true; }; using B88 = TB88<int>;
struct X88 : B88 { char x; };
struct Y88 { [[no_unique_address]] B88 b; char x; };
struct M88 { B88 b; char x; }; struct Q88 : M88 { char y; };
struct B89 { int i; char c; ~B89() = default; private: int : 3; };
struct X89 : B89 { char x; };
struct Y89 { [[no_unique_address]] B89 b; char x; };
struct M89 { B89 b; char x; }; struct Q89 : M89 { char y; };
struct B90 { int i; char c; private: int : 0; };
struct X90 : B90 { char x; };
struct Y90 { [[no_unique_address]] B90 b; char x; };
struct M90 { B90 b; char x; }; struct Q90 : M90 { char y; };
//? X84
//? Y84
//? Q84
//? X85
//? Y85
//? Q85
//? X86
//? Y86
//? Q86
//? X87
//? Y87
//? Q87
//? X88
//? Y88
//? Q88
//? X89
//? Y89
//? Q89
//? X90
//? Y90
//? Q90
