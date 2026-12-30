#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; };
void fr0(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return; } int *a = &h->x; free(h); struct S *k = (struct S *)malloc(sizeof(struct S)); if (k == NULL) { return; } int *b = &k->y; CERASTES_CHECK(!(a < b)); free(k); }
void fr1(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return; } int *a = &h->x; free(h); struct S *k = (struct S *)malloc(sizeof(struct S)); if (k == NULL) { return; } int *b = &k->y; CERASTES_CHECK(a < b); free(k); }
void fr2(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return; } int *a = &h->x; free(h); struct S *k = (struct S *)malloc(sizeof(struct S)); if (k == NULL) { return; } int *b = &k->y; int r = a < b; free(k); }
void fr3(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return; } int *a = &h->x; int *b = &h->y; free(h); CERASTES_CHECK(a < b); }
void fr4(void) { struct S *h = (struct S *)malloc(sizeof(struct S)); if (h == NULL) { return; } int *a = &h->x; int *b = &h->y; free(h); int r = a < b; }
void fr5(void) { int *h = (int *)malloc(sizeof(int)); if (h == NULL) { return; } int *a = h; int *b = h + 1; free(h); CERASTES_CHECK(a < b); }
void fr6(void) { int *a; int *b; { struct S s; a = &s.x; b = &s.y; } CERASTES_CHECK(a < b); }
void fr7(void) { int *a; { struct S s; a = &s.x; } struct S t; int *b = &t.y; CERASTES_CHECK(!(a < b)); }
void fr8(void) { int *a; { struct S s; a = &s.x; } struct S t; int *b = &t.y; CERASTES_CHECK(!(b < a)); CERASTES_CHECK(a < b); }
int main(void) { return 0; }
