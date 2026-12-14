// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 16 (d) (a pointer argument is a pointer variable or the null constant, 0069 item 4's rule as `instance_call_argument_ok` implements it): a lemma call whose pointer argument is `NULL`, for a lemma whose `requires p == NULL` holds there
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: verifies in both modes (twins: lemma_call_null_argument_not_null.c). UNSURE: (a) the null constant accepted as a pointer argument of a lemma whose contract holds no instance (the edg-backend's q28 probe); (b) `NULL` is `__null` or `((void *)0)` after the preprocessor, a null pointer constant of the IL either way, in both modes; (c) a function whose only statement is a ghost statement. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void null_only(int *p)
    CERASTES_REQUIRES(p == NULL)
    CERASTES_ENSURES(p == NULL)
{
})

void use_null(void)
{
  CERASTES_GHOST(null_only(NULL));
}
