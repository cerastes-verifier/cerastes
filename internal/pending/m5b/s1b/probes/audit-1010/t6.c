#include <cerastes.h>
struct opaque;
struct pt { int x; };
void consume(struct opaque *h CERASTES_OWNING, struct pt *q);
int f(struct opaque *h CERASTES_OWNING) { struct pt a; a.x = 1; consume(h, &a); CERASTES_CHECK(a.x == 1); return a.x; }
