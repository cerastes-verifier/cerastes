# vlibc-owner-2, M4.6 session 3: V2's vlibc half: the loop annotations of `src/string.c`, vlibc's own check

Read first: `build/m4.6/s3/briefings/common.md`; your predecessor's briefing `build/m4.6/s3/briefings/vlibc-owner-1.md`,
reports `build/m4.6/s3/vlibc-owner-report-1.md`, `-2.md` and state file `build/m4.6/s3/vlibc-owner-state.md` (read
only; start `build/m4.6/s3/vlibc-owner-2-state.md`); **record 0075** items 12 to 15 (15 closely: the bodies in index
form over plain `char`, a `void *` parameter converted once to a pointer to plain `char`, `memcmp`'s and `strcmp`'s
order by the unsigned value written arithmetically, record 0022 item 7; no lemma: S61 (c)); S61's verified bodies
`internal/pending/m4.6/s1/s61/fixtures/s61_c_{memcpy,memset,memcmp,strcmp,strcpy}.vpr` (their loop invariants) and
`build/m4.6/s3/il-analyst-q/Q/src/memcmp.c`, `strcmp.c` (the il-analyst's user-code bodies that the encoder accepts and
that verify with the helper's two `ensures`); the side session's report. **Your files:** the vlibc clone
`/home/mborland/Documents/cerastes/vlibc` (branch `m4.6-v`); `.claude/worktrees/m4.6-vlibc`; the vlibc scripts in the
m4.6 worktree (`scripts/vlibc_contracts.py`, `vlibc_tree.py`, `check_vlibc_headers.sh`, `test_vlibc_contracts.py`)
and `tests/vlibc/trusted_contracts.txt`. Role name: `vlibc-owner-2`. Machine share: 1 verifier run; builds `-j 8`.

**Frozen for an audit:** the clone's `include/` stays exactly at `fd179cd` (Audit V1 reads it through the clone's
working tree right now). Change only `src/string.c` (and vlibc tests or `CLAUDE.md` if a body change needs it); commit
on `m4.6-v` on top of `fd179cd`, local, without any trailer. A header change you find necessary is a message to the
orchestrator, not an edit.

1. **The annotations.** Write the loop invariants and measures of the six `vlibc_` bodies in `src/string.c` so that
   each verifies against its header contract, keeping the side session's rules (index loops over `size_t`, each `void
   *` converted once at the top, one `return`, no `break`, a comment above each loop). Until the encoder accepts a
   `vlibc_` definition (item 15, being designed by edg-backend-v2), verify each body **as user code**: a scratch copy
   with the names changed (`my_memcpy`, …), `char *` parameters and the header's contract written on it, through
   `build/m4.6/s3/frozen/v1-vlibc/cerastes` (one Silicon run at a time; time each). Report each body's time; a body
   over 120 s or one that does not verify is reported at once by message with what you tried. A body shape the
   encoder refuses is reported to the orchestrator (the edg-backend-v2 is listing them too).
2. **vlibc's native checks** after the change: the nine header forms and the two-unit run programs as before (gcc-16,
   clang-21, C23 and C++20), and **vlibc's own `scripts/check.sh all`** with the side session's workarounds (a
   scratchpad `make` wrapper that caps `-j` at 8; clang-21's sanitizer runtime unpacked from `apt-get download
   libclang-rt-21-dev` into your scratch and `CCC_OVERRIDE_OPTIONS=+-resource-dir=<scratch>`; install nothing), every
   configuration's ctest count. A configuration that cannot run is "not run", with the reason.
3. Report `build/m4.6/s3/vlibc-owner-2-report-1.md` and hand back.
