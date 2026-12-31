#include <utility>
#include <cerastes.h>
struct I1{}; struct V1{ [[no_unique_address]] I1 i; virtual ~V1(); }; struct h1 : virtual V1 { long m; };
class E2{ public: E2(){} }; struct h2 { int a:27; [[no_unique_address]] E2 e; char b:4; };
template<class Z> struct T3 { int i; char c; ~T3() requires true = default; ~T3(){} }; struct h3 : T3<int> { char x; };
struct Ia{}; struct Va{ [[no_unique_address]] Ia i; virtual ~Va(); }; struct Wa : Va {}; struct a1 : virtual Wa { long m; };
struct Ib{}; struct Hb{ [[no_unique_address]] Ib i; }; struct Vb{ Hb h; virtual ~Vb(); }; struct a2 : virtual Vb { long m; };
struct Ic{}; struct Hc{ [[no_unique_address]] Ic i; }; struct Vc{ Hc h[2]; virtual ~Vc(); }; struct a3 : virtual Vc { long m; };
struct Id{}; struct Vd{ [[no_unique_address]] Id i; virtual ~Vd(); }; struct Nd : virtual Vd { long m; }; struct a4 { Nd n; char c; };
struct Ie{}; struct Ve{ [[no_unique_address]] Ie i; virtual ~Ve(); }; struct Ne : virtual Ve { long m; }; struct a5 : Ne { char c; };
struct If{}; struct Uf { union { struct { [[no_unique_address]] If i; int k; } s; long l; }; virtual ~Uf(); }; struct a6 : virtual Uf { long m; };
struct Ig{}; struct Vg{ [[no_unique_address]] Ig i[2]; virtual ~Vg(); }; struct a7 : virtual Vg { long m; };
struct Ih{}; struct V0h{ [[no_unique_address]] Ih i; virtual ~V0h(); }; struct V1h : virtual V0h {}; struct a8 : virtual V1h { long m; };
struct Ii{}; struct Vi{ [[no_unique_address]] Ii i; virtual ~Vi(); }; struct a9 : virtual Vi { long m; char q[3]; short s; };
class E3{ public: E3(){} }; struct b1 { int a:27; int:0; [[no_unique_address]] E3 e; char b:4; };
class E4{ public: E4(){} }; struct b2 { int a:3; long k; [[no_unique_address]] E4 e; char b:4; };
class E5{ public: E5(){} }; struct b3 { int a:3; [[no_unique_address]] E5 e[2]; char b:4; };
class E6{ public: E6(){} }; struct b4i { int a:27; [[no_unique_address]] E6 e; char b:4; }; struct b4 { char c; b4i i; };
class E7{ public: E7(){} }; struct b5i { int a:27; [[no_unique_address]] E7 e; char b:4; }; struct b5 : b5i { char c; };
class E8{ public: E8(){} }; struct b6 { union { int a:27; char q; }; [[no_unique_address]] E8 e; char b:4; };
class E9{ public: E9(){} }; struct b7 { struct { int a:27; }; [[no_unique_address]] E9 e; char b:4; };
class Ea{ public: Ea(){} }; struct b8p { int a:27; }; struct b8 : b8p { [[no_unique_address]] Ea e; char b:4; };
class Eb{ public: Eb(){} }; struct b9p { b9p(){} int a:27; }; struct b9 : b9p { [[no_unique_address]] Eb e; char b:4; };
class Ec{ public: Ec(){} }; class bap { public: bap(){} int a:27; }; struct ba { [[no_unique_address]] bap p; [[no_unique_address]] Ec e; char b:4; };
class Ed{ public: Ed(){} }; struct bb { [[no_unique_address]] Ed e; int a:27; char b:4; };
class Ee{ public: Ee(){} }; struct bc { int a:27; union { struct { [[no_unique_address]] Ee e; } s; char z; }; char b:4; };
struct bd { int a:27; [[no_unique_address]] char e; char b:4; };
enum class Ef : char {}; struct be { int a:27; [[no_unique_address]] Ef e; char b:4; };
template<class Z> struct T4 { int i; char c; ~T4() requires (sizeof(Z)==4) = default; ~T4() requires (sizeof(Z)!=4) {} }; struct c1 : T4<int> { char x; };
template<class Z> struct T5 { int i; char c; ~T5(){} ~T5() requires true = default; }; struct c2 : T5<int> { char x; };
template<class Z> struct T6 { int i; char c; ~T6() requires true {} }; struct c3 : T6<int> { char x; };
struct T7 { int i; char c; ~T7(){} }; struct c4 : T7 { char x; };
struct T8 { int i; char c; T8(); }; struct c5 : T8 { char x; };
struct T9 { int i; char c; ~T9() = default; }; struct c6 : T9 { char x; };
template<class Z> struct Ta { int i; char c; ~Ta() requires true = default; ~Ta(){} }; struct c7i { Ta<int> t[2]; }; struct c7 : c7i { char x; };
template<class Z> struct Tb { int i; char c; ~Tb() requires true = default; ~Tb(){} }; struct c8 { [[no_unique_address]] Tb<int> t; char x; };
template<class Z> struct Tc { int i; char c; Tc() requires true = default; Tc(){} }; struct c9 : Tc<int> { char x; };
template<class Z> struct Td { int i; char c; Td() requires false; }; struct ca : Td<int> { char x; };
template<class Z> struct Te { int i; char c; Te(int) requires false; Te() = default; }; struct cb : Te<int> { char x; };
template<class Z> struct Ua { int i; char c; ~Ua() requires true = default; ~Ua(){} }; struct d1i { Ua<int> t; }; struct d1 : d1i { char x; };
template<class Z> struct Ub { int i; char c; ~Ub() requires true = default; ~Ub(){} }; struct d2 { [[no_unique_address]] struct { Ub<int> t; } q; char x; };
template<class Z> struct Uc { int i; char c; ~Uc() requires true = default; ~Uc(){} }; struct d3i { int z; Uc<int> t; }; struct d3 { [[no_unique_address]] d3i q; char x; };
template<class Z> struct Ud { int i; char c; ~Ud() requires true = default; ~Ud(){} }; struct d4i : Ud<int> { }; struct d4 : d4i { char x; };
struct Ue { int i; char c; Ue(const Ue&) = default; Ue() = default; Ue& operator=(const Ue&) = default; }; struct d5i { Ue t; }; struct d5 : d5i { char x; };
struct Ug { int i; char c; ~Ug() = default; }; struct d6i { Ug t; }; struct d6 : d6i { char x; };
struct Uh { int i; char c; ~Uh(){} }; struct d7i { Uh t; }; struct d7 : d7i { char x; };
struct Ui { int i; char c; private: int k; char z; }; struct d8i { Ui t; }; struct d8 : d8i { char x; };
int q_h1() { return (int)sizeof(std::pair<h1, char>); }
int q_h2() { return (int)sizeof(std::pair<h2, char>); }
int q_h3() { return (int)sizeof(std::pair<h3, char>); }
int q_a1() { return (int)sizeof(std::pair<a1, char>); }
int q_a2() { return (int)sizeof(std::pair<a2, char>); }
int q_a3() { return (int)sizeof(std::pair<a3, char>); }
int q_a4() { return (int)sizeof(std::pair<a4, char>); }
int q_a5() { return (int)sizeof(std::pair<a5, char>); }
int q_a6() { return (int)sizeof(std::pair<a6, char>); }
int q_a7() { return (int)sizeof(std::pair<a7, char>); }
int q_a8() { return (int)sizeof(std::pair<a8, char>); }
int q_a9() { return (int)sizeof(std::pair<a9, char>); }
int q_b1() { return (int)sizeof(std::pair<b1, char>); }
int q_b2() { return (int)sizeof(std::pair<b2, char>); }
int q_b3() { return (int)sizeof(std::pair<b3, char>); }
int q_b4() { return (int)sizeof(std::pair<b4, char>); }
int q_b5() { return (int)sizeof(std::pair<b5, char>); }
int q_b6() { return (int)sizeof(std::pair<b6, char>); }
int q_b7() { return (int)sizeof(std::pair<b7, char>); }
int q_b8() { return (int)sizeof(std::pair<b8, char>); }
int q_b9() { return (int)sizeof(std::pair<b9, char>); }
int q_ba() { return (int)sizeof(std::pair<ba, char>); }
int q_bb() { return (int)sizeof(std::pair<bb, char>); }
int q_bc() { return (int)sizeof(std::pair<bc, char>); }
int q_bd() { return (int)sizeof(std::pair<bd, char>); }
int q_be() { return (int)sizeof(std::pair<be, char>); }
int q_c1() { return (int)sizeof(std::pair<c1, char>); }
int q_c2() { return (int)sizeof(std::pair<c2, char>); }
int q_c3() { return (int)sizeof(std::pair<c3, char>); }
int q_c4() { return (int)sizeof(std::pair<c4, char>); }
int q_c5() { return (int)sizeof(std::pair<c5, char>); }
int q_c6() { return (int)sizeof(std::pair<c6, char>); }
int q_c7() { return (int)sizeof(std::pair<c7, char>); }
int q_c8() { return (int)sizeof(std::pair<c8, char>); }
int q_c9() { return (int)sizeof(std::pair<c9, char>); }
int q_ca() { return (int)sizeof(std::pair<ca, char>); }
int q_cb() { return (int)sizeof(std::pair<cb, char>); }
int q_d1() { return (int)sizeof(std::pair<d1, char>); }
int q_d2() { return (int)sizeof(std::pair<d2, char>); }
int q_d3() { return (int)sizeof(std::pair<d3, char>); }
int q_d4() { return (int)sizeof(std::pair<d4, char>); }
int q_d5() { return (int)sizeof(std::pair<d5, char>); }
int q_d6() { return (int)sizeof(std::pair<d6, char>); }
int q_d7() { return (int)sizeof(std::pair<d7, char>); }
int q_d8() { return (int)sizeof(std::pair<d8, char>); }
