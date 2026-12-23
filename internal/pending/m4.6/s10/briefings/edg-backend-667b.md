# edg-backend-667b (M4.6 session 10): takes over question 667's build from edg-backend-667; freeze c5

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s10`), `$S/briefings/edg-backend-667.md` and `$S/go-667.md`
(the first instance's briefing and go), its state file `$S/edg-backend-667-state.md` (rewritten for you) and its
reports `$S/edg-backend-667-report-{1..7}.md` (plan in `$S/edg-backend-667/plan.md`), then **the record** as it stands
now (decision 0011 item 4, sub-item "No configuration macro read in a verified file", `internal/decisions/0011-verify-driver.md`:
read all of it; route (b) gained a paste precondition today), and Audit A's report `$S/auditor-report-a-1.md`. Role
`edg-backend-667b`: report `$S/edg-backend-667b-report-<k>.md`, state `$S/edg-backend-667b-state.md`, scratch
`$S/edg-backend-667b/`. **Machine share: 2 verifier runs; builds `-j 8` through the build lock.** Your files: as the
first instance's (src/backend, src/driver/selftest.cpp, CMake list, internal/encoding.md).

The working tree holds the first instance's c5 work (built, probed, not frozen; work copy of its binaries in
`$S/edg-backend-667/c5wip/`): `linux`/`unix` formed-name targets again, rule (iii) (every command-line body a root of
the formed-name pool), group H (107 names, `build_headers`), 213 names, self-test 589 checks.

**Your changes, then freeze c5:**
1. **Group H back as formed-name targets.** The first instance set `, false` (not a formed-name target) on the 107 H
   lines. That is unsound: the 79 C names of H that cerastes leaves undefined (`DBL_SNAN`, `DEC32_MAX`, `acospi`, ...)
   leave no expansion record when a paste forms them in an `#if`, so the formed-name route is their only catch. Drop
   the `, false` on every H line (`linux` and `unix` are targets already). After this, every listed name is a
   formed-name target; keep the `form_target` field only if the self-test needs it, else
   remove it (say which).
2. **The paste precondition on the formed-name route (the record's new sentence; the second pool only; the
   `__COUNTER__` pool of `check_preprocessor_operators` unchanged):** a name is formable only when some replacement
   list that feeds the pool holds the paste operator: every `#define` of a verified file whether or not the program
   names it, every command-line macro, and every macro the pool's fixpoint reaches (any origin). Detect the operator
   with the reader's own tokenization (`##` and the digraph `%:%:`, line splices joined); where the reader's two
   readings of a line disagree (the unterminated-literal case), count a paste. With no paste, the route reports
   nothing. With a paste, unchanged (any concatenation of pool tokens, a listed limit).
3. Driver self-test cases for the gate (a paste in an own `#define` never named; a `%:%:`; a paste only in a reached
   system macro; none anywhere) if the structure allows; else say why.
4. **Probes (hook, no Silicon), each reported [R]:** the five tests c3 refused (`tests/memory/struct_member_array_struct_access.c`,
   `struct_member_array_struct_init.c`, `negative/struct_member_array_struct_uninit.c`,
   `negative/loop_heap_read_chain_trap.c`, `tests/scalar/warn_accepted_neighbours.c`) pass the gate, both modes;
   `int a = 1, d = 2, f = 3;` with a `CAT` macro defined: refused (`dadd`/`fadd` formable: the listed limit) and
   without any `##`: passes; `#define CAT(a, b) a##b` with `#if CAT(DBL_, SNAN)` after `<float.h>`: refused; Audit A's
   `$S/audits/a/n/n11_defined_paste_final.c`, `n08_posix_paste_body.c`, `p/c03_curses.c` (with
   `-D'NCURSES_WIDECHAR=__ED ## G__'`), `p/c05_curses_pinned.c`, and report 6's `AP(defined, li, nux)` and
   `DEF(def, ined, li, nux)`: all refused; your own 151-test mini-differential against the base: only the
   re-expected pair differs (the five tests back to base).
5. `scripts/format.sh --check`, the driver self-test, then freeze into `$S/frozen/c5/` (cerastes, cerastes-fe,
   cerastes-vir-selftest, SHA256SUMS, README last). Report 1 with the files changed, the gate's code anchors, the probes,
   and the diff of src/ against c3's snapshot (`git -C $W diff refs/tmp/m4.6-s10-snapA -- src/` into
   `$S/edg-backend-667b/c5-vs-snapA.diff`) for the re-read. Hand back.
**Clock:** the freeze is wanted by about 22:00Z.
