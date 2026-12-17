# edg-backend-v1, M4.6 session 3: V1's encoder half (record 0075 items 12 and 13): design, then build

Read first: `build/m4.6/s3/briefings/common.md`. Then **record 0075** items 12, 13, 14 (all of 14: the contracts,
the helpers, the spelling, question 597's paragraph) and the P93 rows (b), (c), (f) of "Facts"; P93's report
`internal/pending/m4.6/s1/edg-backend-report-3.md` §1 (F3, F4), §4 (c), §5 (the draft through today's driver: every
refusal it met); record 0047 item 2 (contract shapes (A) and (D) of a routine trusted from vlibc); record 0064 item
19 and question 332 (`restrict`, `internal/questions.md`); record 0046 items 3, 4, 6, 8 and 0048 item 2. **Your
files:** `src/backend`, `src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`,
`internal/il-inventory.md`. Role name: `edg-backend-v1`. Machine share: 1.

**Who else works now.** The 597 lift (a negated `cerastes_forall` in a read `pure` function's `ensures`) is designed
(`build/m4.6/s3/part-q-encoder.md`, `part-q-vir.md`) and will be built first, by another edg-backend instance, in
`encode.cpp` (`forall_site_read`, `mark_forall_positions`): you **do not edit `src/` until
`build/m4.6/s3/GO-V1` exists**, which the orchestrator writes after the 597 build has landed. The vlibc-owner is
rewriting vlibc's header (`include/vlibc/string.h` on the clone's branch `m4.6-v`, record 0075 item 14 plus question
616: `strcpy`'s `ensures` restates `__dest[cerastes_strlen(__src)] == 0`) and sets up a second cerastes worktree
`.claude/worktrees/m4.6-vlibc` whose build reads the clone as vlibc; its report
`build/m4.6/s3/vlibc-owner-report-1.md` will list what today's cerastes refuses in calls of the six. Read that report
when it exists; until then read the header from the clone (`git -C /home/mborland/Documents/cerastes/vlibc show
m4.6-v:include/vlibc/string.h`, or `main:` before the branch exists).

## 1. Design (now): `build/m4.6/s3/part-v1-encoder.md`

1. **Item 12, shape (B)** in `recognize_heap_shape` (`encode.cpp` ~28322) and the call path: the exact test that a
   routine trusted from vlibc whose signature mentions `void *` has shape (B) (every `void *` parameter named in
   exactly one range atom; any other contract on such a routine stays the internal error); how each such parameter is
   read as a pointer to plain `char` in its atoms, its quantifier and helper arguments and in `__r == __p`; the one
   explicit cast accepted in a helper's or quantifier's argument (`(const char*)__s1`, the parameter's own
   qualifiers; P93 F3); at a call, the argument's type before its conversion to `void *` must be a pointer to plain
   `char` (with qualifiers), else **`byte_range`** (a new tag: its `diagnostics.def` line, M8); a `void *` result
   discarded or converted back to a pointer to plain `char` (any other use: refused, say how). Positive
   identification throughout; say what an argument that is a `void *` variable, a `char *` reached through a cast from
   `int *`, or a `signed char *` gets.
2. **Item 13, `restrict`**: both sites that refuse a `restrict` parameter today (find them: the routine's
   declarations, glibc's first declaration of `memcpy` with `__restrict`, the shim's redeclaration without it; C's
   `restrict` and C++'s `__restrict`); the acceptance on a routine trusted from vlibc when every `restrict`-qualified
   pointer parameter is named by an atom of its contract; a user's declaration or definition with `restrict` stays
   refused (M8). Say which declaration's parameter qualifiers the encoder sees.
3. What item 14's contracts need from the encoder beyond 12 and 13 (`cerastes_strlen` as an element index and in a
   count `+ 1`, the five-parameter `__vlibc_byte_same` with a lower bound, `cerastes_forall` over a `void *`-read
   parameter, the helpers' bodies in the shim, the `vlibc_` twins); P93 (b): no driver change (check it still holds).
4. What `check.cpp` needs (for the il-analyst: shape (B) methods, the call), as a list.
5. Every refusal kept or added, with its message and tag; the `internal/encoding.md` paragraph.
Probe (no Silicon, the regeneration hook) with the baseline binaries `build/m4.6/s3/base/bin/` and, once the
vlibc-owner reports it built, the `m4.6-vlibc` worktree's binary (which reads the new header). Hand back (report 1)
when the design is written.

## 2. Build (after `GO-V1`)

Implement, build (`flock`), probe, `scripts/format.sh --check`, and hand back (report 2). The orchestrator coordinates
the joint build with the il-analyst's `check.cpp` part and freezes the binary.
