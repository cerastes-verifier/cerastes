// expect: rejected cerastes-uninit_ref_initialized @ L23
// expect: rejected cerastes-uninit_ref_initialized @ L30
// expect: rejected cerastes-uninit_ref_initialized @ L37
// mode: c23, c++20
// verify-options: --strict-init
// twin: tests/memory/init_strict_ok.c
// Pins: 0065 item 6 (trap 6; audit round B, finding 5 (a); question 475): under --strict-init a stepped ref_to_uninit pointer may move to an initialized object, so the update itself is refused, at the update: a marked GLOBAL (gq++, the auditor's s2_strict.c L20), a marked MEMBER stepped through a pointer (t->q += 1, L27) and a marked member stepped as a value (int *w = t->q--, L34); the marked parameters and locals are in ptr_step_reject_strict_uninit.c
// Pre-registered from the auditor's probe s2_strict.c (3 refusals, both modes, build/m4.5e2/audit-B), before any run on the recomposed joined build: rejected
#include <cerastes.h>
#include <stddef.h>

struct T {
  int *q CERASTES_REF_TO_UNINIT;
  int k;
};

CERASTES_REF_TO_UNINIT static int *gq = NULL;

void a_global_step(void)
    CERASTES_REQUIRES(cerastes_owns(gq))
    CERASTES_ENSURES(cerastes_owns(gq))
{
  gq++;  // <- here
}

void b_member_step(struct T *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t))
{
  t->q += 1;  // <- here
}

void c_member_value(struct T *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t))
{
  int *w = t->q--;  // <- here
  (void)w;
}
