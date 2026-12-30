struct I {};
struct V1 { [[no_unique_address]] I i; virtual ~V1(); };
struct N1 : virtual V1 { long m; };
struct V9 { [[no_unique_address]] I i; };
struct W9 : virtual V9 { long m; };
struct Wa : virtual V9 { };
struct Wb : Wa { long m; };
struct Wc : virtual Wa { long m; };
struct Wd : virtual I, V1 { long m; };
struct We : V1 { long m; };
struct Wf : virtual We, virtual V1 { long k; };
//? N1
//? W9
//? Wa
//? Wb
//? Wc
//? Wd
//? We
//? Wf
