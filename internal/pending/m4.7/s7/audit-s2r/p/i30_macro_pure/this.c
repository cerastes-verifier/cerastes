#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
CERASTES_PURE int one(void) { return 1; }
int main(void) { int k = 1; CERASTES_CHECK(k == one()); return 0; }
