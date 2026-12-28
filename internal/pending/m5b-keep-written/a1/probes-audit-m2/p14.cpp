enum E { A = 1, B = 2, C = 3 };
enum class G : unsigned char { R = 31, T = 32 };
struct M { enum { K = 10, L }; static constexpr int N = 11; static constexpr E ce = B; };
template<E e, class T> constexpr E pick(T) { return e; }
constexpr E cc(bool b) { return b ? B : C; }
int f(int n, M m)
{
    int r = n + (E){ B }; r += n + E{ E{ B } }; r += n + int{ B }; r += n + (int){ B };
    r += n + static_cast<const E&>(B); r += n + (const E&)B; r += n + E(E(B));
    r += n + pick<B>(1); r += n + cc(true); r += n + M::ce; r += n + m.ce; r += n + m.K; r += n + (m, M::K); r += n + M::N;
    r += n + (true ? B : throw 1); r += n + (true ? (B) : C); r += n + (B == B ? M::K : M::L);
    r += n + ([]() -> E { return B; })(); r += n + noexcept(B); r += n + ({ int q = 1; (void)q; B; });
    int a1[(E){ B }]; int a2[E{ E{ B } }]; int a3[int{ B }]; int a4[M::ce]; int a5[m.K]; int a6[cc(true)]; int a7[true ? B : throw 1]; int a8[M::K]; int a9[(M::L)];
    using enum G; r += (int)R + (int)G::T; const E &rb = B; E v1 = E{ B }; E v2{ E{} }; E v3 = E(); E v4 = {}; E v5 = static_cast<E>(2); E v6 = E(B); E v7{ B }; E v8 = { B };
    auto v9 = B; const auto &v10 = G::R; decltype(B) v11 = B; r += rb + v9 + (int)v10;
    return r + (int)sizeof(a1) + (int)sizeof(a2) + (int)sizeof(a3) + (int)sizeof(a4) + (int)sizeof(a5) + (int)sizeof(a6) + (int)sizeof(a7) + (int)sizeof(a8) + (int)sizeof(a9);
}
