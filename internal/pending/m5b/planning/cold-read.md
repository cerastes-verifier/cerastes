# The cold read of M5b's plan (2026-12-22)

A read-only agent (general-purpose, Opus) read the plan as it stood before its last revision (39,877 bytes), with
no part of the planning's conversation: only the plan's path and the repository. Its report is below as it was
handed back. Its section numbers are the plan's of that time.

**What the planning did with it** (the plan as approved, `.claude/plans/m5b-edg-fork.md`): all four blocking
findings and all nine should-fix findings are in the text, and the three notes.
- 1: rule P gives the invocations an event stands in, outermost first, if the front end's `macro_context` can be
  had, and says which reader is sound without them; the `W` shape is a test of T-P.
- 2: rule O's last sentence but one (a mixed set named other than as a callee is the name error); T-O lists the
  places and has `apply(h)` as a test; Part O's stop is three times the measured cost, not twice.
- 3: §8 exempts a fix-up of rule M whose cause is a named upstream commit, each listed for Audit M2.
- 4: edg-fork-m alone commits on `cerastes-m5b`; only the orchestrator moves `cerastes`.
- 5: the site is `scan_if_expr` (checked by the planner: `preproc.c` 460 to 491, `scan_pp_expression` at `expr.c`
  54069; 2312 to 2342 are `#embed`'s); the `folding.c` lines are the cold reader's, not checked; `#if -1 > 0u` is T-I's.
- 6: T-Q's paths 13 and 14 (checked by the planner: `decls.c` 785 to 812).
- 7, 8: rule A2 reworded (every attribute that is not registered and is kept nowhere in the IL), T-A walks the
  attribute positions with the il-analyst's IL column; A1 names `extern "C"` and `__extension__`.
- 9: R2's walk is an addition to the rescan's own error state; T-R lists the positions.
- 10: R's check through cerastes's front end is edg-box's, a probe row of Part E.
- 11: the assembly's rule for a commit that does not apply cleanly.
- 12: session 3's final rehearsal runs on the tree the pin moves from.
- 13: §3's "What moves to session 2 first".
- Notes: the bounded waits on `run.sh`'s `done` file (§6); the outputs of run U's failing cases against run T's
  (§3, Lane M 4); the auditors' binaries (§3, Audits).

---

I checked the plan against `main`, `m4.7`, `s16` and the fork's git objects at `c7c4769bca`. I built nothing and did not contact the box or upstream.

## BLOCKING

**1. §2 P: the outermost macro position cannot identify an annotation's argument.**
- Take `#define W(e) cerastes_check(__COUNTER__ >= 0)` and then `W(1)`. The outermost invocation is `W`, a user macro. A reader that refuses only when the outermost macro is an annotation would accept the program Audit G built.
- The notes ask to refuse "exactly those reached from an annotation's argument" (`notes/m5.md` 216-226). The two positions in rule P cannot decide that.
- **Fix:** report the whole chain of enclosing macro invocations. `lexical.c` ~9210 has `macro_context` under `RECORD_MACRO_INVOCATIONS`; T-P should check whether it is enabled. Until then, say the only sound reader refuses every event. Add the `W` shape to T-P's tests.

**2. §2 O: "a resolution that selects a real function is untouched" does not hold when an overload set is passed as an argument.**
- The claim comes from report 4 §5, which argues about the callee's own candidates only.
- Example: `apply(h)` or `requires { apply(h); }`, where `h` mixes a real and a ghost function. A second match makes `apply`'s parameter non-deduced. Resolution then fails, or picks a real fallback `apply(...)`. The ghost is never in `apply`'s candidate set.
- `&h` with a target type has the same problem. This is my reasoning from the language rules, not a run.
- Record 0074 item 16(b) closes this today, but Part O's stated consumer is the session that lifts item 16.
- **Fix:** outside spec-only code, naming a mixed set other than as the callee is the name error. Add these forms to T-O.

**3. §2 M and §8 contradict each other on re-recording.**
- Rule M allows fix-up commits that change recordings moved by upstream. The last merge needed nine such `.rto` files (`side-sessions.md`, commit `92cf5497f3`).
- §8 makes "a recording other than R1's three" an owner question whose default is "unchanged". Run M then cannot match its expected result.
- **Fix:** in §8, exempt re-recordings explained by a named upstream commit, each listed for Audit M2.

**4. §3 and §6 contradict each other on who moves `cerastes-m5b`.**
- Lane M steps 2 and 4 have edg-fork-m merge and cherry-pick onto it. §6 says "nobody but the orchestrator moves `cerastes-m5b`".
- **Fix:** let edg-fork-m move `cerastes-m5b`, and only the orchestrator move `cerastes`.

## SHOULD-FIX

**5. Context, "The owed items' sites": wrong location for Part I.**
- `preproc.c` 2322 and 2341 are the `#embed` `limit` and `offset` checks.
- `#if` is evaluated by `scan_if_expr` (about 460-491, as `side-sessions.md` 49-52 says) through `scan_pp_expression`. The overflow codes are set in `folding.c` (388, 3066, 3625 and others).
- T-I should also decide `#if -1 > 0u`, where a conversion wraps and no arithmetic does.

**6. §2 Q: two paths are missing from T-Q.**
- `attach_decl_attributes_to_entity` skips `reconcile_must_match_attributes` for an explicit specialization of a member template of a class template (`decls.c` 789-807). A check placed beside the reconcile call misses it. Row 4 does not name this case.
- Attributes arrive in both `id_attributes` and `prefix_attributes`. No row covers the leading position, or several declarators sharing one prefix.
- **Fix:** add both rows, and require the check on both branches and both lists.

**7. §2 A2: "that the front end does not act on" is a judgement, and scopes are missing.**
- **Fix:** report every unregistered attribute of an attribute-declaration.
- Add class scope (`struct S { [[x::y]]; };`) and linkage-specification blocks to T-A.
- Add attributes before declarations that may keep none, such as `static_assert`. `decls.c` 21658-21669 rejects only registered ones there.

**8. §2 A1: say what happens to `extern "C"` and `__extension__` before the attribute-declaration.**
- They stand outside its attribute list. Item 13 calls them harmless with the anchor; A1 is meant to hold without it.

**9. §2 R2: the fallback is weaker than the rule.**
- Reading the closure's signature cannot see an error in the body.
- The parenthesis also omits captures, default arguments, `noexcept`, and template or `requires` clauses.
- **Fix:** make the signature check an addition, not an alternative. Add those positions to T-R.

**10. §3 Lane R: its check through cerastes's front end has no binary.**
- Part E builds the merge and the assembled tip, never `m5b-r` alone, and `W` may not be built.
- **Fix:** assign the four-program check to edg-box at the assembled tip.

**11. §3 step 4: there is no rule for a cherry-pick conflict.**
- R and Q are audited on `c7c4769bca`, but the plan says upstream changed `decls.c`, `templates.c` and `expr.c`.
- **Fix:** a commit that does not apply cleanly gets a scoped re-read before Run T.

**12. §5: the rehearsal baseline will go stale.**
- It uses `main` at pin `f6ef17b29e`. The real move starts from `main` plus M4.7 at `0fb5ec0fc8`.
- **Fix:** session 3's final Part E uses `main` after M4.7's merge or, if that has not happened, `m4.7`'s tip.

**13. §9, realism: session 1 is unlikely to fit in 10 hours.**
- It has four audits, three suite runs, two rehearsals and about 200 upstream commits to class. Every box run must also wait for the two live sessions' full checks.
- **Fix:** land the merge alone after Run M and Audit M2. Then move, in this order: the three-compiler comparison, Q's probe row, Lane Q's landing. Keep T-U's list, because Audit M2 needs it.

## NOTES

- **Waiting on the box (§6):** a foreground Bash call ends at 10 minutes, and a suite run took 11 minutes at 48 jobs. Tell agents to poll `run.sh`'s `done` file in bounded calls.
- **`cmp_run.py`** compares only the status field, so a fork change inside an already failing baseline case is invisible. Diff the outputs of Run U's failures against Run T's.
- **Auditor binaries:** the plan does not name them. Point each auditor at the lane's stock build.

**Verified:**
- Pins on all three branches, ancestry of the cited commits, both remotes, the clone's checkout and the `~/Documents/compiler` link.
- Flag values and the free bit 0x10.
- The cited lines in `attribute.h`, `attribute.c`, `macro.c`, `decls.c` (771-822, 21581-21612) and `error_msg.txt` 1928. The counter increments in one place, and each pragma operator has one caller.
- The cited tools, tests, page example and `m4.7` files that I looked up.
- 1000-1049 appears free in `questions.md` on all three branches; the one match is a bound in prose.
- The plan's size, 39,877 bytes.

**Not checked:** upstream's tip `5f9fcbce53`, its 50 commits and changed files; the box's state and images; the bisection result; every claim that needs a build.
