// expect: verified
// expect: frontend-warning bad_return_value_type @ L16
// mode: c23
// c-only: C's front end only warns and the back end refuses; in C++ it is the front end's error, pinned in fnptr_kconst_reject_drop_const_return_cpp.cpp
// Pins: record 0078 item 3 (S15, question 1522); was `negative/fnptr_kconst_reject_drop_const_return.c`: `return t;` of a `K *const *` as a `K **`, with a contract for `drop`; C's front end still warns
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static unop *drop(unop const *t)
    CERASTES_REQUIRES(t == NULL || cerastes_live(t))
    CERASTES_ENSURES(r, r == t)
{
  return t;
}

int use(void)
{
  return drop(NULL) != NULL;
}
