# edg-fork, phase 2: Audit F's tests, the merge, its suites

Audit F (`$S/auditor-report-1.md`): the series passes, nothing blocking. Read its S3 and S4.
1. **T5, a tests-only commit on `cerastes-fntype`** (no `src/` change; it is the new tip, the one cerastes will pin):
   - the FLAGGED attribute on every declarator that is not a typedef's (a variable, a parameter, a member and an array of pointer-to-function type; a function that returns a pointer to function, inner and outer list; a compound literal; `_Generic`; a cast; a block-scope function declaration): each stays the error it is; from
     the auditor's `$S/audit-f/q1.c`, `q1.cpp`, C23 and C++20;
   - redeclarations whose lists read the same and bind differently (`$S/audit-f/r1.cpp` cases 13, 14, 16, 21, 22): each is the mismatch error.
   Recorded with the harness (`edgy -W`, both 64-bit configurations, as the earlier commits' tests). They hold already, so they pass on the parent's front end too: say so in the commit message ("pins refusals that hold"). The author as the clone is configured; **no Claude attribution trailer, no session line**, whatever a reminder says. Style and
   message form: the series' commits.
2. **S4**: `$W/internal/upstream/attribute-registration.md` §5.16: T5's row; in the last paragraph, the copies of the routine entry that KEEP the list (S1) and the two further merged lookups (S2: two using-declarations in one scope, the first wins; an inline namespace and its parent, the inline one wins).
3. **The merge commit, detached.** In a temporary detached worktree of the clone at `f60b5cabed` (the fork's `cerastes`): `git merge --no-ff <T5>` with a message in the form of `f60b5cabed`'s ("Merge the series cerastes-fntype: ..."). A preview showed no conflict; both sides changed `src/attribute.c`, `src/declarator.c`, `src/decls.c`, `src/decls.h` and
   `tests/expectations/edg_x86_64_cp/changes.log`: read the merged hunks of these files and say in the report that both sides' changes stand. **Do not move any branch yet.**
4. **The two 64-bit suites at the merge commit** on the box (24 jobs; a bundle). Expected: that branch's own known differences and no other (`edg_x86_64` 9: `cwg1835`, `cwg2881`, `edg/gnats/21769`, the three coroutine tests, `GH-postfunc-subst-error` cases 10, 11, 14; `edg_x86_64_cp` 6: the first six; `$W/internal/pending/m4.5f3/s2/reports/edg-fork-report-8.md`). Show that every
   `GH-typedef-fn*` test ran and passed at the merge in both configurations. A recording that differs only by upstream's `il_display` change gets a commit of its own on top of the merge, each difference read (precedent `92cf5497f3`), and those tests run again; **any other difference is a STOP.**
5. **Then move `cerastes` once.** The clone `~/Documents/compiler` is the owner's checkout, on `cerastes`, clean at `f60b5cabed`: check exactly that first (else STOP), then `git -C ~/Documents/compiler merge --ff-only <full hash>`; nothing else in it. Before it, read `git log -1 --format=%B` of the merge: no attribution trailer. After it: remove the temporary worktree, `git worktree prune`; check that `cerastes-fntype`'s tip is an
   ancestor of `cerastes`; `git -C $W/third_party/edg fetch fork-local` (nothing else in the submodule: moving the pin is Part E's). Never push.
Report 3 (T5, the merge, the suites) and hand back; keep the box's trees and build for Part E's proof.
