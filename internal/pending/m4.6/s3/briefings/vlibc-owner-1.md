# vlibc-owner, M4.6 session 3: vlibc's `<string.h>` to record 0075, the scripts, the second worktree

Read first: `build/m4.6/s3/briefings/common.md`. Then the plan's §0 bullets "vlibc" and "The push order"; **record
0075** items 12 to 15 and the P93 (b) row of "Facts"; the vlibc side session's report
`internal/pending/m4.6/s1/vlibc-side/m4.6-string-report.md` (all of it); vlibc's `CLAUDE.md` (in the clone); records
0046 items 3, 4, 6, 8 and 0048 items 2, 5 (for `vlibc_contracts.py`). Role name: `vlibc-owner` (a test-mutator
instance). **Your files:** the vlibc clone `/home/mborland/Documents/cerastes/vlibc` (you are its only writer this
session); the cerastes worktree `.claude/worktrees/m4.6-vlibc` (you create it); in the m4.6 worktree
`scripts/vlibc_contracts.py`, `scripts/vlibc_tree.py`, `scripts/check_vlibc_headers.sh`,
`scripts/test_vlibc_contracts.py`, `tests/vlibc/trusted_contracts.txt`. Commits in the clone are local, without any
attribution trailer; never push. Machine share: 1 verifier run at a time; builds `-j 8`.

## 1. The header (now)

In the clone, a branch `m4.6-v` from `main` (`c0b172f`, the side session's drafts; `main` = `origin/main`). Rewrite
`include/vlibc/string.h` to record 0075 item 14 exactly:
- `__vlibc_byte_same(size_t __k, const char* __a, const char* __b, size_t __i, size_t __n)`: `!(__i <= __k && __k <
  __n) || __a[__k] == __b[__k]` (the lower bound `i`: question 604);
- `__vlibc_bytes_equal` gets its two `ensures` (`!__r || cerastes_forall(__vlibc_byte_same, __a, __b, __i, __n)` and
  `__r || !cerastes_forall(__vlibc_byte_same, __a, __b, __i, __n)`); the second is refused by cerastes until the 597
  lift lands this session;
- the contracts pass `0` as the lower bound (`cerastes_forall(__vlibc_byte_same, …, 0, __n)`); where a `void *`
  parameter is a helper's or quantifier's argument, the explicit cast to a pointer to plain `char` with the
  parameter's own qualifiers (`(const char*)__s1`, `(char*)__dest`; item 12: C++ needs it, EDG #167) and no other cast;
- **`strcpy`'s and `vlibc_strcpy`'s `ensures` gain the ground row `__dest[cerastes_strlen(__src)] == 0`** (question
  616, logged this session);
- `memset`'s range for `__c` stays `-128 <= __c && __c <= 255` (S61 (c));
- the parenthesized names `memcpy`, `memset`, `strcpy` stay (P93 (b)); no `#undef`; the comment "DRAFT" goes; the
  `vlibc_` twins repeat their standard names' contracts token for token (0048 item 2);
- `CLAUDE.md`'s open clause on the fortify `#undef` for `<string.h>` is closed with P93 (b)'s finding (no `#undef`;
  the parenthesized names; cerastes's driver refuses `-D_FORTIFY_SOURCE`).
`src/string.c` is V2's (the loop annotations, later); do not change it now unless the header change forces it.
Compile-check the header natively as the side session did (gcc-16 and clang-21, C23 and C++20, `-Wall -Wextra
-Werror`, the nine header-check forms), **without** vlibc's `scripts/check.sh` (unlimited `make -j`; clang's
sanitizer runtime is missing here). Commit on `m4.6-v`.

## 2. The cerastes scripts (now)

`scripts/vlibc_contracts.py` admits the new header: the parenthesized declarator for exactly the names the shim
declares that way (`memcpy`, `memset`, `strcpy`), the helpers with bodies (`CERASTES_PURE` functions under `__vlibc_`
names), `void *` parameters, and whatever else the header's text needs; each admitted form positively identified,
each with a case in `scripts/test_vlibc_contracts.py` (and a refused twin). `tests/vlibc/trusted_contracts.txt`: the
twelve new declarations. `scripts/check_vlibc_headers.sh`: `<string.h>` and `<cstring>` covered as `<stdlib.h>` is.
Run `python3 scripts/test_vlibc_contracts.py`, `vlibc_contracts.py check` (against the clone's header) and
`check_vlibc_headers.sh` (say exactly against which vlibc tree each ran).

## 3. The second worktree (now, after 1)

`git -C /home/mborland/Documents/cerastes/cerastes worktree add -b m4.6-vlibc .claude/worktrees/m4.6-vlibc m4.6` (a
named branch: `scripts/vlibc_tree.py` refuses `CERASTES_VLIBC_SRC` on a detached cerastes HEAD). Its submodules from
the m4.6 worktree's (`--reference`, or symlinks of `third_party/edg`, `third_party/silicon`, `build/edg`,
`build/tools` as the audit worktrees do; never a second EDG stock build). Configure and build its `build/cmake` with
the clone as vlibc (`CERASTES_VLIBC_SRC=/home/mborland/Documents/cerastes/vlibc`, the clone checked out at `m4.6-v`;
session 1's P93 did a second build in about a minute: `internal/pending/m4.6/s1/edg-backend-report-3.md` §5), and an
`env.sh` there whose `CERASTES_VLIBC_DIR` is the clone. That worktree is scratch (removed at the row's close); this
session's cerastes changes reach it later by an `rsync` of `src/`, `include/`, `scripts/` from the m4.6 worktree when
the orchestrator says.

## 4. What cerastes refuses today (after 3)

In `m4.6-vlibc`, `cerastes verify` (one at a time) of small callers of each of the six through `<string.h>` (C23) and
`<cstring>` (C++20), in your scratch: list every refusal with its message (expected: shape (B)'s internal error for a
`void *` routine, `restrict` from the platform's first declaration, the converse `ensures`). The list goes into
`build/m4.6/s3/vlibc-owner-report-1.md`: it is the work the other owners must land. Do not fast-forward the clone's
`main` or touch `third_party/vlibc`: the orchestrator says when.
