class D0 { public: D0() {} };
struct D2 : D0 { D2() {} };
struct G1 { int m0; unsigned m1 : 18; int : 9; [[no_unique_address]] D2 m2; char m3 : 4; };
struct G2 { int m0; unsigned m1 : 18; [[no_unique_address]] D0 m2; char m3 : 4; };
struct G3 { int m0; unsigned m1 : 18; [[no_unique_address]] D0 m2; char m3; };
struct G4 { int m1 : 9; [[no_unique_address]] D0 m2; char m3; };
struct G5 { int m1 : 9; [[no_unique_address]] D0 m2; char m3 : 4; };
struct G6 { int m1 : 3; [[no_unique_address]] D0 m2; char m3 : 4; };
struct G7 { int m1 : 3; [[no_unique_address]] D0 m2; int m3 : 4; };
struct G8 { char m0; int m1 : 3; [[no_unique_address]] D0 m2; int m3 : 4; char c; };
struct G9 { int m0; [[no_unique_address]] D0 m2; int m3 : 4; int m4 : 9; };
struct Ga { int m1 : 27; [[no_unique_address]] D0 m2; char m3 : 4; };
struct Gb { int m1 : 27; char m3 : 4; };
struct Gc { int m1 : 18; int : 9; [[no_unique_address]] D0 m2; char m3 : 4; };
//? G1
//? G2
//? G3
//? G4
//? G5
//? G6
//? G7
//? G8
//? G9
//? Ga
//? Gb
//? Gc
