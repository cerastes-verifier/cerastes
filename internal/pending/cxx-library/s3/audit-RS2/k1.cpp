struct D0 {};
struct I {};
struct D1 { [[no_unique_address]] I i; };
struct D2 : D1 { [[no_unique_address]] D0 m0; virtual ~D2() = default; };
struct D4 { [[no_unique_address]] short m0; };
struct D5 : virtual D2, D4, private D1 { [[no_unique_address]] long m0; [[no_unique_address]] D4 m1; };
struct E {};
struct V1 : E { virtual ~V1(); };
struct A1 : virtual V1, E { };
struct A2 : virtual V1, E { long m0; short s; };
struct A3 : virtual V1, E { long m0; };
struct A4 : virtual V1 { E e; };
struct A5 : virtual V1 { [[no_unique_address]] E e; short s; };
struct A6 : virtual V1, E { long m0; char c; };
//? D5
//? A1
//? A2
//? A3
//? A4
//? A5
//? A6
struct P1 { char a[2]; short b : 9; int : 3; } __attribute__((packed));
#pragma pack(push, 4)
struct P2 { char a[2]; short b : 9; int : 3; };
struct P3 { char a[2]; short b : 9; };
struct P4 { char a; int b : 9; };
struct P5 { char a; long b : 37; };
#pragma pack(pop)
#pragma pack(push, 1)
struct P6 { char a; int b : 9; };
struct P7 { char a : 3; int b : 9; short c; };
struct P8 { unsigned char a; unsigned long b : 40; };
#pragma pack(pop)
//? P1
//? P2
//? P3
//? P4
//? P5
//? P6
//? P7
//? P8
