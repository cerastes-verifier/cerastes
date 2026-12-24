#include <cerastes.h>
#include <stddef.h>
int f(void) { static int s_annot; s_annot = 1; CERASTES_CHECK(&s_annot != NULL); return s_annot; }
