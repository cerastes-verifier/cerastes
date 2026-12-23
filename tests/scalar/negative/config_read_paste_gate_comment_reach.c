// expect: rejected cerastes-config_macro_read @ L10
// expect: native-ok
// mode: c23, c++20; platform: linux
// twin: tests/scalar/config_no_paste_one_letter_names.c
// Pins: the raw reach of the paste gate (record 0011 item 4; Audit A2's B1; the orchestrator's settlement of the gate and the pieces): the program has no paste operator of its own, but its comment names `INT64_C`, a macro of <stdint.h> that pastes; the gate opens on the raw identifier runs of the spliced text, comments included, whether or not the reader sees a token there, so the one-letter parameters and locals `u`, `n`, `i`, `x` form `unix` (the pieces are the reader's identifiers). Refused though nothing forms it: the same listed limit as config_read_paste_one_letter_names.c, reached through a comment instead of a macro of the program's. The twin is the same locals with no pasting macro named anywhere, which verifies
// Pre-registered from record 0011 item 4 (the c6 build) and the orchestrator's message of 2026-12-21, before any run on c6: route (b), one error, at the earliest place in a verified file that supplies a piece: the parameter line (`u` and `n`, L10; `i` L14 and `x` L15 follow). `platform: linux` because `unix` is defined by cerastes on Linux and the macOS list is not measured. UNSURE only if c6 counts the pieces differently; the test-mutator confirms the line on c6 (question 160).
#include <cerastes.h>
#include <stdint.h>
// INT64_C is named only in this comment.
int f(int u, int n)
    CERASTES_REQUIRES(0 <= u && u < 100 && 0 <= n && n < 100)
    CERASTES_ENSURES(r, r == u + n)
{
  int i = u;
  int x = n;
  return i + x;
}
