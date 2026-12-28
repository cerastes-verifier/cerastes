static_assert(true, "m0");
struct S0 { static_assert(sizeof(int) == 4, "m1"); int x; };
template<class T> struct T0 { static_assert(sizeof(T) >= 1, "m2"); T x; void mf() { static_assert(sizeof(T) >= 1, "m2b"); } };
int f(int n)
{
    static_assert(true, "m3");
    struct L { static_assert(sizeof(int) == 4, "m4"); int y; int g() { static_assert(true, "m5"); return y; } };
    auto l = [](auto a) { static_assert(sizeof(a) >= 1, "m6"); struct K { static_assert(true, "m7"); int z; }; K k{ 1 }; return k.z; };
    L q{ n }; { static_assert(true, "m8"); }
    struct [[deprecated("d1")]] DL { int w; }; enum EL { E1 [[deprecated("d2")]] = 3 }; [[maybe_unused]] int u = 0;
    return l(n) + q.g();
}
template<class T> int h(T t) { static_assert(sizeof(T) >= 1, "m9"); struct M { static_assert(sizeof(T) >= 1, "m10"); T v; }; M m{ t }; return (int)m.v; }
T0<int> t0; int k() { t0.mf(); return h(1) + h('c') + f(2); }
template<class T> concept C = requires(T t) { t; }; namespace N { static_assert(C<int>, "m11"); }
const char *s0 = "m4"; const char *s1 = "m10"; const char *s2 = "d1";
