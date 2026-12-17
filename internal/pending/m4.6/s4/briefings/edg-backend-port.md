# edg-backend-port, M4.6 session 4: V2's text correction now; question 628's port after Commit 4

Read first: `build/m4.6/s4/briefings/common.md`. Role name: `edg-backend-port`. **Your files:** `src/backend`,
`src/driver`, the build, `internal/encoding.md`, `internal/il-inventory.md`, `scripts/object_identity.py`. Machine share
3 (no Silicon unless a probe needs it). `W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`.

## Part 1 (now): `internal/encoding.md`'s V2 paragraph, text only

Re-read V2d (`build/m4.6/s4/auditor-v2d/report.md`, should-fix S1 to S5) found that the type search in a byte-range
definition's body does not read some unevaluated positions. They are **listed limits**, not fixed (no third build
round). Correct `$W/internal/encoding.md`'s paragraph "vlibc's own sources (record 0075 item 15 ...)" (the bullet on
"`void *` in the body" and the unevaluated forms) so that it states exactly which positions are searched (the operand
of `sizeof`/`alignof`/`__datasizeof`, a `typeof (expression)`/`decltype` type, the type of any expression, the type
and initializer of an automatic local declaration; the free kinds; functions and arrays walked; everything else not
shown free; a folded constant whose recorded expression cannot be fetched not shown free) and which are **not**
searched (a `static` local's type and initializer, an unused `typedef`, the definition's own parameter types, a scalar
compound literal's type, the attributes of a type: `trk_for_type_attributes` is followed without reading its
attributes). The record's wording is `build/m4.6/s4/drafts/0075-item15-asbuilt.md` (read it; do not edit it). **Do not
touch any file under `src/` in this part** (the commit's source must equal what was proven). Hand back with report
`build/m4.6/s4/edg-backend-port-report-1.md` (the diff).

## Part 2 (when told: after Commit 4 is cut): port question 628's refusal into the m4.6 worktree

Inputs: `build/m4.6/s4/sys.patch` (and `build/m4.6/s4/sys-patch.sh` that made it), the builder's report
`build/m4.6/s4/edg-backend-sys-report-2.md`, the design `build/m4.6/s4/part-sys-encoder.md`, the record text
`build/m4.6/s4/drafts/0011-item4-628.md` (the rule; read it), Audit SYS `build/m4.6/s4/auditor-sys/report.md`. Steps:
1. `git -C $W apply build/m4.6/s4/sys.patch` (check first); the new files `git add -N`.
2. **Audit SYS's should-fix items 3 and 4**, each a small change: (3) the message of `program_file_read_as_system`
   names the third cause too (a file marked as a system file by `#pragma GCC system_header`, whose own refusal the early
   end hides), keeping the two facts and the repair; (4) `system_read.cpp` reads `primary->next`: a second top-level
   record is `internal_inconsistency` (positive identification). Also correct the code comment of `byte_param_in_type`
   in `encode.cpp` that calls a `trk_for_type_attributes` typeref expression-free (comment only: its attributes are
   not read, a listed limit of record 0075 item 15).
3. Build (`flock build/m4.6/build.lock cmake --build build/cmake`), freeze `build/m4.6/s4/frozen/sys/` (README, sha256,
   source tree id from a temporary index as v2d's README has it).
4. Proofs on frozen/sys: `cerastes --selftest`; the VIR self-test identical to `build/m4.6/s4/base/selftest`;
   `scripts/format.sh --check`; `regen_vpr.py` of the whole corpus and `vprdiff` against `build/m4.6/s4/base/vpr`
   (every existing program identical; new files only V2's and the sysroute tests' that reach Viper); `rejections.py
   --base` + `rejtexts.py` (no existing pin changed; additions = V2's + the sysroute pins); your probes of the four
   constructs, nested, `-I<system dir>`, the vadefs `#include_next` route (Audit SYS S2) and a `#pragma GCC
   system_header` file (the new message); `python3 scripts/object_identity.py`'s constants as the patch set them
   (its self-test only, as `check.sh` runs it).
5. Report `build/m4.6/s4/edg-backend-port-report-2.md` and hand back.
