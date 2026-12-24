#include <cerastes.h>
CERASTES_PREDICATE bool cell(const int* p) { return cerastes_owns(*p) && cerastes::live(p); }
CERASTES_PURE int idem(int x) CERASTES_DECREASES(x) { return x; }
CERASTES_PURE bool nonneg(const int* p, int i) { return p[i] >= 0; }
struct Node
{
    CERASTES_OWNING Node* next;
    CERASTES_REF_TO_UNINIT int* buf;
};
void take(CERASTES_OWNING_N(n) int* p, unsigned n, CERASTES_MUST_INIT int* out, CERASTES_NOT_INVALIDATING int* keep)
    CERASTES_PRE(cerastes_owns_range(p, n) && cerastes::reads(*keep))
    CERASTES_POST(cerastes_owns_range(p, n));
int f(int* p, int n)
    CERASTES_REQUIRES(n > 0 && cell(p) && cerastes_forall(nonneg, p))
    CERASTES_ENSURES(r, r == cerastes_old(n) && cerastes_old_value(idem(n)) == n)
{
    CERASTES_UNINIT int u;
    u = n;
    CERASTES_UNFOLD(cell(p));
    CERASTES_FOLD(cell(p));
    CERASTES_CHECK(u > 0 && cerastes_seq_len(cerastes_seq_of(int, 1, 2)) == 2);
    CERASTES_CHECK(cerastes::seq<int>(1, 2).size() == 2 && cerastes_unfolding(cell(p), *p) >= 0);
    for (int i = 0; i < n; ++i)
        CERASTES_INVARIANT(0 <= i) CERASTES_DECREASES(n - i) {}
    CERASTES_GHOST(int g = 0);
    return n;
}
CERASTES_LEMMA(void lemma(int n))
int cerastes_probe_end = __cplusplus > 0;
