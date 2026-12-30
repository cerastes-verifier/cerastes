#include <initializer_list>
#include <cstddef>
struct E0 {};
struct B56 { long i : 40; };
struct X56 : B56 { char x; };
struct Y56 { [[no_unique_address]] B56 b; char x; };
struct M56 { B56 b; char x; }; struct Q56 : M56 { char y; };
struct B57 { long i : 33; char c : 3; };
struct X57 : B57 { char x; };
struct Y57 { [[no_unique_address]] B57 b; char x; };
struct M57 { B57 b; char x; }; struct Q57 : M57 { char y; };
struct B58 { int i; char c; enum E : char { q } e; };
struct X58 : B58 { char x; };
struct Y58 { [[no_unique_address]] B58 b; char x; };
struct M58 { B58 b; char x; }; struct Q58 : M58 { char y; };
struct B59 { long double i; char c; };
struct X59 : B59 { char x; };
struct Y59 { [[no_unique_address]] B59 b; char x; };
struct M59 { B59 b; char x; }; struct Q59 : M59 { char y; };
struct B60 { __int128 i; char c; };
struct X60 : B60 { char x; };
struct Y60 { [[no_unique_address]] B60 b; char x; };
struct M60 { B60 b; char x; }; struct Q60 : M60 { char y; };
struct B61 { long double i; };
struct X61 : B61 { char x; };
struct Y61 { [[no_unique_address]] B61 b; char x; };
struct M61 { B61 b; char x; }; struct Q61 : M61 { char y; };
struct B62 { double i; long double* c; char d; };
struct X62 : B62 { char x; };
struct Y62 { [[no_unique_address]] B62 b; char x; };
struct M62 { B62 b; char x; }; struct Q62 : M62 { char y; };
struct B63 { int i; char c; int z[0]; };
struct X63 : B63 { char x; };
struct Y63 { [[no_unique_address]] B63 b; char x; };
struct M63 { B63 b; char x; }; struct Q63 : M63 { char y; };
struct B64 { int i; char c; int z[]; };
struct B65 { int (*f)(); char c; };
struct X65 : B65 { char x; };
struct Y65 { [[no_unique_address]] B65 b; char x; };
struct M65 { B65 b; char x; }; struct Q65 : M65 { char y; };
struct B66 { int i; std::nullptr_t n; char c; };
struct X66 : B66 { char x; };
struct Y66 { [[no_unique_address]] B66 b; char x; };
struct M66 { B66 b; char x; }; struct Q66 : M66 { char y; };
struct B67 { std::nullptr_t n; char c; };
struct X67 : B67 { char x; };
struct Y67 { [[no_unique_address]] B67 b; char x; };
struct M67 { B67 b; char x; }; struct Q67 : M67 { char y; };
struct B68 { int i; char16_t c; };
struct X68 : B68 { char x; };
struct Y68 { [[no_unique_address]] B68 b; char x; };
struct M68 { B68 b; char x; }; struct Q68 : M68 { char y; };
struct B69 { wchar_t w; char8_t c; };
struct X69 : B69 { char x; };
struct Y69 { [[no_unique_address]] B69 b; char x; };
struct M69 { B69 b; char x; }; struct Q69 : M69 { char y; };
//? X56
//? Y56
//? Q56
//? X57
//? Y57
//? Q57
//? X58
//? Y58
//? Q58
//? X59
//? Y59
//? Q59
//? X60
//? Y60
//? Q60
//? X61
//? Y61
//? Q61
//? X62
//? Y62
//? Q62
//? X63
//? Y63
//? Q63
//? X65
//? Y65
//? Q65
//? X66
//? Y66
//? Q66
//? X67
//? Y67
//? Q67
//? X68
//? Y68
//? Q68
//? X69
//? Y69
//? Q69
