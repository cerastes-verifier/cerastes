struct I {};
struct J {};
struct V1 { [[no_unique_address]] I i; virtual ~V1(); };
struct V2 : I { virtual ~V2(); };
struct V3 { [[no_unique_address]] I i; [[no_unique_address]] J j; virtual void f(); };
struct N1 : virtual V1 { long m; };
struct N2 : virtual V2 { long m; };
struct N3 : virtual V3 { long m; };
struct N4 : virtual V2, I { long m; };
struct N5 : virtual V1 { virtual void g(); int m; };
struct V4 { union { I a; }; virtual void f(); };
struct N6 : virtual V4 { long m; };
struct V5 { int : 0; virtual void f(); };
struct N7 : virtual V5 { long m; };
struct V6 { int : 5; virtual void f(); };
struct N8 : virtual V6 { long m; };
struct V7 : virtual V2 { };
struct N9 : virtual V7 { long m; };
struct V8 { virtual void f(); struct T { [[no_unique_address]] I i; }; [[no_unique_address]] T t; };
struct Na : virtual V8 { long m; };
//? N1
//? N2
//? N3
//? N4
//? N5
//? N6
//? N7
//? N8
//? N9
//? Na
