#include <cerastes.h>
struct pt { int x; };
int g;
void touch(int *p CERASTES_MUST_INIT);
int caller(void) { int a; touch(&a); return a; }
