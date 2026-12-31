#include <cerastes.h>
#include <string.h>
struct cm { const int id; int count; };
struct ca { const int tag[2]; int k; };
struct el { int a[2]; int k; };
static const int K[3] = {1, 2, 3};
static const struct el T[2] = {{{1, 2}, 3}, {{4, 5}, 6}};
static int x1; static int x2;
static int *const Q[2] = {&x1, &x2};
static const int *current = K;
CERASTES_PURE bool z(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] == 0; }
void c1(struct ca *p) CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_forall(z, p->tag, 2)) { } //R
void c2(struct cm *p); 
void c3(struct cm *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)); //R
void c4(struct cm *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n)); //R
void c5(struct cm *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p) && p->id == cerastes_old(p->id));
void c6(void) { current = K; } //R
void c7(void) { struct el c = T[1]; } //R
void c8(void) { int t = Q[0] == &x1 ? 1 : 0; } //R
void c9(void) { char d[4]; memcpy(d, (const char *)K, 2); } //R
int c10(void) CERASTES_REQUIRES(current == K) { return *(current + 1); }
void c11(void) CERASTES_REQUIRES(K[0] == 1) ; //R
int main(void) CERASTES_ENSURES(r, r == K[0]) { return 1; } //R
