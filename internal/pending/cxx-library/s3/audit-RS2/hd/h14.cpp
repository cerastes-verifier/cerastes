#include <initializer_list>
#include <cstddef>
struct E0 {};
struct B14 { int i; char c; B14(B14&&) = delete; };
struct X14 : B14 { char x; };
struct Y14 { [[no_unique_address]] B14 b; char x; };
struct M14 { B14 b; char x; }; struct Q14 : M14 { char y; };
struct B15 { int i; char c; B15& operator=(B15&&) = delete; };
struct X15 : B15 { char x; };
struct Y15 { [[no_unique_address]] B15 b; char x; };
struct M15 { B15 b; char x; }; struct Q15 : M15 { char y; };
struct B16 { int i; char c; void* operator new(unsigned long); };
struct X16 : B16 { char x; };
struct Y16 { [[no_unique_address]] B16 b; char x; };
struct M16 { B16 b; char x; }; struct Q16 : M16 { char y; };
struct B17 { int i; char c; friend bool operator==(const B17&, const B17&) = default; };
struct X17 : B17 { char x; };
struct Y17 { [[no_unique_address]] B17 b; char x; };
struct M17 { B17 b; char x; }; struct Q17 : M17 { char y; };
struct B18 { int i; char c; private: void f(); };
struct X18 : B18 { char x; };
struct Y18 { [[no_unique_address]] B18 b; char x; };
struct M18 { B18 b; char x; }; struct Q18 : M18 { char y; };
struct B19 { int i; char c; private: static int s; };
struct X19 : B19 { char x; };
struct Y19 { [[no_unique_address]] B19 b; char x; };
struct M19 { B19 b; char x; }; struct Q19 : M19 { char y; };
struct B20 { int i; char c; private: using T = int; };
struct X20 : B20 { char x; };
struct Y20 { [[no_unique_address]] B20 b; char x; };
struct M20 { B20 b; char x; }; struct Q20 : M20 { char y; };
struct B21 { int i; char c; private: struct N {}; public: enum { z }; };
struct X21 : B21 { char x; };
struct Y21 { [[no_unique_address]] B21 b; char x; };
struct M21 { B21 b; char x; }; struct Q21 : M21 { char y; };
struct B22 { int i; char c; private: B22(const B22&) = default; };
struct X22 : B22 { char x; };
struct Y22 { [[no_unique_address]] B22 b; char x; };
struct M22 { B22 b; char x; }; struct Q22 : M22 { char y; };
struct B23 { int i; char c; private: B23(const B23&, int); };
struct X23 : B23 { char x; };
struct Y23 { [[no_unique_address]] B23 b; char x; };
struct M23 { B23 b; char x; }; struct Q23 : M23 { char y; };
struct B24 { private: int i; public: char c; };
struct X24 : B24 { char x; };
struct Y24 { [[no_unique_address]] B24 b; char x; };
struct M24 { B24 b; char x; }; struct Q24 : M24 { char y; };
struct B25 { protected: int i; char c; };
struct X25 : B25 { char x; };
struct Y25 { [[no_unique_address]] B25 b; char x; };
struct M25 { B25 b; char x; }; struct Q25 : M25 { char y; };
struct B26 { int i; private: struct { char c; }; };
struct X26 : B26 { char x; };
struct Y26 { [[no_unique_address]] B26 b; char x; };
struct M26 { B26 b; char x; }; struct Q26 : M26 { char y; };
struct B27 { int i; private: union { char c; }; };
struct X27 : B27 { char x; };
struct Y27 { [[no_unique_address]] B27 b; char x; };
struct M27 { B27 b; char x; }; struct Q27 : M27 { char y; };
//? X14
//? Y14
//? Q14
//? X15
//? Y15
//? Q15
//? X16
//? Y16
//? Q16
//? X17
//? Y17
//? Q17
//? X18
//? Y18
//? Q18
//? X19
//? Y19
//? Q19
//? X20
//? Y20
//? Q20
//? X21
//? Y21
//? Q21
//? X22
//? Y22
//? Q22
//? X23
//? Y23
//? Q23
//? X24
//? Y24
//? Q24
//? X25
//? Y25
//? Q25
//? X26
//? Y26
//? Q26
//? X27
//? Y27
//? Q27
