#include <cerastes.h>
CERASTES_LEMMA(void lemma_in_own_header(int n)
    CERASTES_REQUIRES(0 <= n && n < 1000)
    CERASTES_ENSURES(n < 1001)
{
})
