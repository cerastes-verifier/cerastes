struct D0 {};
struct I {};
struct D1 { [[no_unique_address]] I i; };
struct D4 { [[no_unique_address]] short m0; };
struct V0 { virtual ~V0(); };
struct V2 : I { virtual ~V2(); };
struct V3 : D1 { virtual ~V3(); };
struct K1 : virtual V3, D4, private D1 { [[no_unique_address]] long m0; [[no_unique_address]] D4 m1; };
struct K2 : virtual V3, D1 { long m0; short m1; };
struct K3 : virtual V3, D4, D1 { long m0; };
struct K4 : virtual V2, D4, I { long m0; short m1; };
struct K5 : virtual V2, D4, I { long m0; };
struct K6 : D4, I { I i; long m0; short m1; };
struct K7 : I { [[no_unique_address]] I i; long m0; };
struct K8 : D4, I { long m0; [[no_unique_address]] D4 m1; };
struct K9 : virtual V0, D4, I { long m0; [[no_unique_address]] D4 m1; };
struct Ka : virtual V2, I { long m0; [[no_unique_address]] D4 m1; };
struct Kb : virtual V2, D4 { long m0; [[no_unique_address]] D4 m1; };
struct Kc : virtual V2, D4, I { long m0; [[no_unique_address]] D4 m1; };
struct Kd : virtual V2 { [[no_unique_address]] I i; short a; long m0; short m1; };
struct Ke : virtual V2 { long m0; [[no_unique_address]] I i; short a; };
//? K1
//? K2
//? K3
//? K4
//? K5
//? K6
//? K7
//? K8
//? K9
//? Ka
//? Kb
//? Kc
//? Kd
//? Ke
