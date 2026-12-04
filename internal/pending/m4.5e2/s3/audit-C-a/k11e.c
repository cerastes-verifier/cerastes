// audit C-a item 2: elements of two rows of one matrix, and members of two elements of one array of structures
#include <cerastes.h>
#include <stddef.h>
struct G { int x; int y; }; struct G gs; int gm[2][3];
int k11(void) { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; int *p = &m[0][1]; int *q = &m[1][0]; CERASTES_CHECK(!(p < q)); return *p + *q; }
int k12(void) { struct G v[2] = {{1, 2}, {3, 4}}; int *p = &v[0].y; int *q = &v[1].x; CERASTES_CHECK(!(p < q)); return *p + *q; }
