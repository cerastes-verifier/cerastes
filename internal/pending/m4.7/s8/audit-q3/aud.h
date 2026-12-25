#include <cerastes.h>
#include <stdio.h>
#undef CERASTES_CHECK
#undef CERASTES_FOLD
#undef CERASTES_UNFOLD
#define CERASTES_FOLD(...) ((void)0)
#define CERASTES_UNFOLD(...) ((void)0)
#define CERASTES_CHECK(e) ((e) ? (void)0 : (void)printf("FALSE %d\n", __LINE__))
#undef cerastes_unfolding
#define cerastes_unfolding(p, e) (e)
