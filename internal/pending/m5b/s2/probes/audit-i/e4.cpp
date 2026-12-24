struct B { constexpr virtual ~B() {} };
struct D : B { constexpr ~D() {} };
union U { constexpr U() : d() {} constexpr ~U() {} D d; };
constexpr int f() { U u; B &b = u.d; b.~B(); return 0; }
int a[f() + 1];
