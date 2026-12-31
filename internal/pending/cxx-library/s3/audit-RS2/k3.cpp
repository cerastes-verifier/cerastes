struct D0 {};
struct I {};
struct D1 { [[no_unique_address]] I i; };
struct D2 : D1 { [[no_unique_address]] D0 m0; virtual ~D2() = default; };
struct D2b : I { [[no_unique_address]] D0 m0; virtual ~D2b() = default; };
struct D2c : D1 { virtual ~D2c() = default; };
struct D4 { [[no_unique_address]] short m0; };
struct D4b { short m0; };
struct L1 : virtual D2, D4, private D1 { [[no_unique_address]] long m0; [[no_unique_address]] D4 m1; };
struct L2 : virtual D2b, D4, I { long m0; [[no_unique_address]] D4 m1; };
struct L3 : virtual D2c, D4, D1 { long m0; [[no_unique_address]] D4 m1; };
struct L4 : virtual D2, D4b, D1 { long m0; [[no_unique_address]] D4 m1; };
struct L5 : virtual D2, D4b, D1 { long m0; short m1; };
struct L6 : virtual D2, D1 { long m0; short m1; };
struct L7 : virtual D2, D1 { long m0; };
struct L8 : virtual D2, D4b, D1 { long m0; };
struct M2 { [[no_unique_address]] D1 a; [[no_unique_address]] D0 m0; long v; };
struct M3 : D4b, D1 { [[no_unique_address]] M2 m; };
//? D1
//? D2
//? D2b
//? L1
//? L2
//? L3
//? L4
//? L5
//? L6
//? L7
//? L8
//? M3
