// expect: rejected cerastes-uninit_ref_initialized @ L19
// expect: rejected cerastes-uninit_ref_initialized @ L27
// mode: c23, c++20
// verify-options: --strict-init
// twin: tests/memory/init_strict_ok.c
// Pins: 0065 item 6 (trap 6): a must_init or ref_to_uninit parameter that is stepped and then passed on to a marked parameter is uninit_ref_initialized under --strict-init: the update is an Assign, so assigned_params sees it and the parameter is no longer 'passed unchanged' (unsound if the step were another node kind)
// Pre-registered from record 0065 item 6, before any run
#include <cerastes.h>

void init(int *p CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 0);

void stepped_must(int *p CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p++;
  init(p);  // <- here
}

void stepped_ref(int *p CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p += 1;
  init(p);  // <- here
}
