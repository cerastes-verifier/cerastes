// expect: rejected cerastes-preprocessor_state_change @ L9
// expect: native-ok
// mode: c23, c++20; platform: linux
// twin: tests/annotations/pp_paste_ident_outer_harmless.c
// Pins: 0074 item 18, the preprocessor channel (the owner's Q-s4-1; an over-refusal pin, fail closed): glibc's `ElfW(type)` of `<link.h>` reaches `_ElfW_1(e,w,t) e##w##t`, a paste whose three operands are parameters, so the rule refuses the program at the earliest own-file place that makes the macro reachable: the use of `ElfW`. Platform: linux only (decision 0031, tests/README.md): the test relies on glibc's `<link.h>` (Apple's headers have no `ElfW`); on another platform it is reported as skipped
// Pre-registered from the owner's decision Q-s4-1 (2026-12-14), before any run on r7 (the fix build does not exist yet): one `cerastes-preprocessor_state_change` at the line that writes `ElfW` (the macro `_ElfW_1` is reached from it); UNSURE [I]: the build may name the line of `#include <link.h>` or report a second reachable macro of glibc's headers
#include <cerastes.h>
#include <link.h>
typedef ElfW(Addr) addr_t;
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
