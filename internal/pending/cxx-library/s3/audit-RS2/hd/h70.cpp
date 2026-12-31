#include <initializer_list>
#include <cstddef>
struct E0 {};
struct B70 { int i; char c; B70* next; };
struct X70 : B70 { char x; };
struct Y70 { [[no_unique_address]] B70 b; char x; };
struct M70 { B70 b; char x; }; struct Q70 : M70 { char y; };
struct B71 { int i; char c; int B71::* m; char d; };
struct X71 : B71 { char x; };
struct Y71 { [[no_unique_address]] B71 b; char x; };
struct M71 { B71 b; char x; }; struct Q71 : M71 { char y; };
struct B72 { int i; char c; void (B72::* m)(); char d; };
struct X72 : B72 { char x; };
struct Y72 { [[no_unique_address]] B72 b; char x; };
struct M72 { B72 b; char x; }; struct Q72 : M72 { char y; };
struct B73 { int& r; char c; };
struct X73 : B73 { char x; };
struct Y73 { [[no_unique_address]] B73 b; char x; };
struct M73 { B73 b; char x; }; struct Q73 : M73 { char y; };
struct B74 { int&& r; char c; };
struct X74 : B74 { char x; };
struct Y74 { [[no_unique_address]] B74 b; char x; };
struct M74 { B74 b; char x; }; struct Q74 : M74 { char y; };
struct B75 { int i; char c; static inline int k = 3; void f() volatile; };
struct X75 : B75 { char x; };
struct Y75 { [[no_unique_address]] B75 b; char x; };
struct M75 { B75 b; char x; }; struct Q75 : M75 { char y; };
struct B76 { int i; char c; bool operator<=>(const B76&) const = default; };
struct X76 : B76 { char x; };
struct Y76 { [[no_unique_address]] B76 b; char x; };
struct M76 { B76 b; char x; }; struct Q76 : M76 { char y; };
struct B77 { int i; char c; virtual ~B77() = default; };
struct X77 : B77 { char x; };
struct Y77 { [[no_unique_address]] B77 b; char x; };
struct M77 { B77 b; char x; }; struct Q77 : M77 { char y; };
struct B78 { int i; char c; B78() = default; B78(const B78&) = default; ~B78() = default; };
struct X78 : B78 { char x; };
struct Y78 { [[no_unique_address]] B78 b; char x; };
struct M78 { B78 b; char x; }; struct Q78 : M78 { char y; };
struct B79 { int i; char c; constexpr ~B79() {} };
struct X79 : B79 { char x; };
struct Y79 { [[no_unique_address]] B79 b; char x; };
struct M79 { B79 b; char x; }; struct Q79 : M79 { char y; };
struct B80 { int i; char c; constexpr ~B80() = default; };
struct X80 : B80 { char x; };
struct Y80 { [[no_unique_address]] B80 b; char x; };
struct M80 { B80 b; char x; }; struct Q80 : M80 { char y; };
struct B81 { int i; char c; B81(const volatile B81&); };
struct X81 : B81 { char x; };
struct Y81 { [[no_unique_address]] B81 b; char x; };
struct M81 { B81 b; char x; }; struct Q81 : M81 { char y; };
struct B82 { int i; char c; B82(const B82&, int = 0); };
struct X82 : B82 { char x; };
struct Y82 { [[no_unique_address]] B82 b; char x; };
struct M82 { B82 b; char x; }; struct Q82 : M82 { char y; };
struct B83 { int i; char c; B83(B83&) = default; };
struct X83 : B83 { char x; };
struct Y83 { [[no_unique_address]] B83 b; char x; };
struct M83 { B83 b; char x; }; struct Q83 : M83 { char y; };
//? X70
//? Y70
//? Q70
//? X71
//? Y71
//? Q71
//? X72
//? Y72
//? Q72
//? X73
//? Y73
//? Q73
//? X74
//? Y74
//? Q74
//? X75
//? Y75
//? Q75
//? X76
//? Y76
//? Q76
//? X77
//? Y77
//? Q77
//? X78
//? Y78
//? Q78
//? X79
//? Y79
//? Q79
//? X80
//? Y80
//? Q80
//? X81
//? Y81
//? Q81
//? X82
//? Y82
//? Q82
//? X83
//? Y83
//? Q83
