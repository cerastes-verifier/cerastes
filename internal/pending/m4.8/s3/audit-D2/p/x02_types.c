#include <cerastes.h>
#include <stdlib.h>
union u { int a; char c; }; 
struct bf { int a : 3; };
struct vo { volatile int a; };
struct an { struct { int x; }; int y; };
struct vp { void *p; };
struct __attribute__((packed)) pk { char c; int x; };
struct own { CERASTES_OWNING int *p; };
struct cown { const int id; CERASTES_OWNING int *p; };
struct pt { int x; int y; };
struct cpt { const int x; int y; };
struct carr { const struct pt a[2]; int k; };
struct cmat { const int id; int m[2][2]; };
struct mat { int m[2][2]; };
void g1(void) { union u v; v.a = 1; } //R
void g2(void) { struct bf v; v.a = 1; } //R
void g3(void) { struct vo v; v.a = 1; } //R
void g4(void) { struct an v; v.y = 1; } //R
void g5(void) { struct vp v; v.p = NULL; } //R
void g6(void) { struct pk v; v.x = 1; } //R
void g7(void) { struct own v[2]; v[0].p = NULL; } //R
void g8(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) { struct cown v = {1, NULL}; } //R
void g9(void) { struct carr v = {{{1, 2}, {3, 4}}, 5}; } //R
void g10(void) { struct cmat v[2] = {{1, {{1}}}, {2, {{1}}}}; } //R
void g11(struct cpt *p CERASTES_MUST_INIT) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { p->y = 1; } //R
void g12(void) { struct cpt *p = &(struct cpt){1, 2}; } //R
void g14(void) { struct pt m[2][2]; m[0][0].x = 1; } //R
void g15(void) { int m[2][3]; int (*p)[3] = m; } //R
void g16(void) { int a[2][2][2][2]; a[0][0][0][0] = 1; } //R
static int g3d[2][2][2]; //R
void g17(int m[][3], int i) CERASTES_REQUIRES(0 <= i && i < 2 && cerastes_owns_range(m[i], 3)) { } //R
void g18(int m[][3]) CERASTES_REQUIRES(cerastes_owns_range(m, sizeof(m[0]) / 6)) { } //R
void g19(void) { struct mat v[2]; struct mat t; v[0].m[0][0] = 1; t = v[0]; } //R
void g20(int n, int a[n]) { } //R
void g21(int a[static 4]) { } //R
void g22(void) { int a[3] = {[2] = 5}; } //R
void g23(void) { CERASTES_OWNING int *a[2]; a[0] = NULL; } //R
