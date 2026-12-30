#include <initializer_list>
#include <cstddef>
struct E0 {};
struct B42 { int i; char c; template<class U> B42& operator=(U&&); };
struct X42 : B42 { char x; };
struct Y42 { [[no_unique_address]] B42 b; char x; };
struct M42 { B42 b; char x; }; struct Q42 : M42 { char y; };
struct B43 { int i; char c; template<class U = int> B43(U* = nullptr); };
struct X43 : B43 { char x; };
struct Y43 { [[no_unique_address]] B43 b; char x; };
struct M43 { B43 b; char x; }; struct Q43 : M43 { char y; };
template<class Z> struct TB44 { int i; char c; template<class U> requires (sizeof(U) == 99) TB44(U); }; using B44 = TB44<int>;
struct X44 : B44 { char x; };
struct Y44 { [[no_unique_address]] B44 b; char x; };
struct M44 { B44 b; char x; }; struct Q44 : M44 { char y; };
struct B45 { int i; char c; template<int N> B45(int (&)[N]); };
struct X45 : B45 { char x; };
struct Y45 { [[no_unique_address]] B45 b; char x; };
struct M45 { B45 b; char x; }; struct Q45 : M45 { char y; };
struct B46 { int i; char c; B46(std::initializer_list<int>); };
struct X46 : B46 { char x; };
struct Y46 { [[no_unique_address]] B46 b; char x; };
struct M46 { B46 b; char x; }; struct Q46 : M46 { char y; };
struct B47 { int i; bool c : 1; };
struct X47 : B47 { char x; };
struct Y47 { [[no_unique_address]] B47 b; char x; };
struct M47 { B47 b; char x; }; struct Q47 : M47 { char y; };
struct B48 { int i; bool c : 1; int : 0; };
struct X48 : B48 { char x; };
struct Y48 { [[no_unique_address]] B48 b; char x; };
struct M48 { B48 b; char x; }; struct Q48 : M48 { char y; };
struct B49 { int i; int : 0; char c; };
struct X49 : B49 { char x; };
struct Y49 { [[no_unique_address]] B49 b; char x; };
struct M49 { B49 b; char x; }; struct Q49 : M49 { char y; };
struct B50 { int : 0; int i; char c; };
struct X50 : B50 { char x; };
struct Y50 { [[no_unique_address]] B50 b; char x; };
struct M50 { B50 b; char x; }; struct Q50 : M50 { char y; };
struct B51 { int i; char c : 4; char : 4; };
struct X51 : B51 { char x; };
struct Y51 { [[no_unique_address]] B51 b; char x; };
struct M51 { B51 b; char x; }; struct Q51 : M51 { char y; };
struct B52 { int i; char c : 8; };
struct X52 : B52 { char x; };
struct Y52 { [[no_unique_address]] B52 b; char x; };
struct M52 { B52 b; char x; }; struct Q52 : M52 { char y; };
struct B53 { int i; int c : 8; };
struct X53 : B53 { char x; };
struct Y53 { [[no_unique_address]] B53 b; char x; };
struct M53 { B53 b; char x; }; struct Q53 : M53 { char y; };
struct B54 { int i; long c : 8; };
struct X54 : B54 { char x; };
struct Y54 { [[no_unique_address]] B54 b; char x; };
struct M54 { B54 b; char x; }; struct Q54 : M54 { char y; };
struct B55 { long i; int c : 24; };
struct X55 : B55 { char x; };
struct Y55 { [[no_unique_address]] B55 b; char x; };
struct M55 { B55 b; char x; }; struct Q55 : M55 { char y; };
//? X42
//? Y42
//? Q42
//? X43
//? Y43
//? Q43
//? X44
//? Y44
//? Q44
//? X45
//? Y45
//? Q45
//? X46
//? Y46
//? Q46
//? X47
//? Y47
//? Q47
//? X48
//? Y48
//? Q48
//? X49
//? Y49
//? Q49
//? X50
//? Y50
//? Q50
//? X51
//? Y51
//? Q51
//? X52
//? Y52
//? Q52
//? X53
//? Y53
//? Q53
//? X54
//? Y54
//? Q54
//? X55
//? Y55
//? Q55
