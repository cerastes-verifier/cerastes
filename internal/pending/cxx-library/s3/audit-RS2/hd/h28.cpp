#include <initializer_list>
#include <cstddef>
struct E0 {};
struct B28 { int i; char c; ~B28() noexcept(false) = default; };
struct X28 : B28 { char x; };
struct Y28 { [[no_unique_address]] B28 b; char x; };
struct M28 { B28 b; char x; }; struct Q28 : M28 { char y; };
struct B29 { int i; char c; private: ~B29() = default; friend struct Z; };
struct X29 : B29 { char x; };
struct Y29 { [[no_unique_address]] B29 b; char x; };
struct M29 { B29 b; char x; }; struct Q29 : M29 { char y; };
struct B30 { int i; int* const p = nullptr; char c; };
struct X30 : B30 { char x; };
struct Y30 { [[no_unique_address]] B30 b; char x; };
struct M30 { B30 b; char x; }; struct Q30 : M30 { char y; };
struct B31 { int i; char c[1]; };
struct X31 : B31 { char x; };
struct Y31 { [[no_unique_address]] B31 b; char x; };
struct M31 { B31 b; char x; }; struct Q31 : M31 { char y; };
struct B32 { int i; char c = 1; };
struct X32 : B32 { char x; };
struct Y32 { [[no_unique_address]] B32 b; char x; };
struct M32 { B32 b; char x; }; struct Q32 : M32 { char y; };
struct B33 { int i {}; char c; };
struct X33 : B33 { char x; };
struct Y33 { [[no_unique_address]] B33 b; char x; };
struct M33 { B33 b; char x; }; struct Q33 : M33 { char y; };
struct B34 { struct { int i; char c; }; };
struct X34 : B34 { char x; };
struct Y34 { [[no_unique_address]] B34 b; char x; };
struct M34 { B34 b; char x; }; struct Q34 : M34 { char y; };
struct B35 { struct { int i; char c; } s; };
struct X35 : B35 { char x; };
struct Y35 { [[no_unique_address]] B35 b; char x; };
struct M35 { B35 b; char x; }; struct Q35 : M35 { char y; };
struct B36 { struct { int i; char c; } s[2]; };
struct X36 : B36 { char x; };
struct Y36 { [[no_unique_address]] B36 b; char x; };
struct M36 { B36 b; char x; }; struct Q36 : M36 { char y; };
struct B37 { union { int i; char c[5]; }; };
struct X37 : B37 { char x; };
struct Y37 { [[no_unique_address]] B37 b; char x; };
struct M37 { B37 b; char x; }; struct Q37 : M37 { char y; };
struct B38 { union { int i; char c[5]; } u; };
struct X38 : B38 { char x; };
struct Y38 { [[no_unique_address]] B38 b; char x; };
struct M38 { B38 b; char x; }; struct Q38 : M38 { char y; };
struct B39 { union { struct { int i; char c; }; long l; }; };
struct X39 : B39 { char x; };
struct Y39 { [[no_unique_address]] B39 b; char x; };
struct M39 { B39 b; char x; }; struct Q39 : M39 { char y; };
struct B40 { int i; char c; B40& operator=(const B40&) & = default; };
struct X40 : B40 { char x; };
struct Y40 { [[no_unique_address]] B40 b; char x; };
struct M40 { B40 b; char x; }; struct Q40 : M40 { char y; };
struct B41 { int i; char c; B41& operator=(B41) { return *this; } };
struct X41 : B41 { char x; };
struct Y41 { [[no_unique_address]] B41 b; char x; };
struct M41 { B41 b; char x; }; struct Q41 : M41 { char y; };
//? X28
//? Y28
//? Q28
//? X29
//? Y29
//? Q29
//? X30
//? Y30
//? Q30
//? X31
//? Y31
//? Q31
//? X32
//? Y32
//? Q32
//? X33
//? Y33
//? Q33
//? X34
//? Y34
//? Q34
//? X35
//? Y35
//? Q35
//? X36
//? Y36
//? Q36
//? X37
//? Y37
//? Q37
//? X38
//? Y38
//? Q38
//? X39
//? Y39
//? Q39
//? X40
//? Y40
//? Q40
//? X41
//? Y41
//? Q41
