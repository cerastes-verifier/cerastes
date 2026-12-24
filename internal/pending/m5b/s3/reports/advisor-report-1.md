# Advisor report 1, M5b session 3 (Opus for Fable, on the owner's word): before the landing, before the close

**Landing: PROCEED. The fork's `cerastes` may move by fast-forward to `9a224d16f2` and be pushed. Close: proceed after the changes (findings 1 to 5, all text or a filed list).**
Three questions, all settled; none is the owner's. No blocking finding.

## 1. Landing: settled, yes. Fails closed; no soundness content for cerastes until the pin moves
Agrees with the recommendation. What the sources show:
- `707518db46` is an ancestor of the tip, and GitHub's `cerastes` still stood there when I looked. `cerastes` is checked out in no worktree.
- What was audited is what lands: `src` and `doc` of `088471cc57` (third read) and `db189714a1` are equal, and nothing under `src/` differs from `db189714a1` to the tip. The later text commit adopts the auditor's wording on all of his points.
- Run T5 (`db189714a1`, six suites): 32 and 31 differences = run J's six and five, plus the 26 new cases without a recording. The one `FAIL` (`-using-friend-ok` 4, `_cp`) is explained and moved to its own file. V3 at `9a224d16f2`: `changes` 0 and 0.
- No older test file or recording changed (only `edg_x86_64_cp/changes.log`), `il_def.h` is unchanged, no attribution trailer, no "cerastes" in an added line; the pin `c8a18a5c47`, `f6ef17b29e`, `0fb5ec0fc8` and `602e10f496` are ancestors.
- The rehearsal at `db189714a1`: no must-fail test would verify; the only rejection that vanishes has its named commit.
Do it so that a non-fast-forward is refused: fetch, then `git push cerastes-verifier cerastes-m5b:cerastes`, no force; then move the local branch the same way.
"No session pins this tip before the pin move" (handoff) must stay: `m5b.md` "Owed by the pin move" 1, 14, 15.

## 2. The rulings
**1036: settled, (a), listed and not built.** Fails closed. The better reason is not "third round": EDG applies `struct __attribute__((packed)) Y *p;` to `Y` in ORDINARY code too, where clang and gcc do not, so cerastes has to refuse the attribute everywhere, and that refusal covers ghost code. A refusal in ghost code alone would have no consumer.
*(b), not taken:* about 15 lines, a fourth read and more suite runs, and the ordinary-code form stays. Condition: whoever lifts packed or aligned layouts needs the rule first; it is in `m5b.md`'s list for M8, keep it there.
1031 to 1035: no objection. 1031 (b) rests on the first audit (as strict); 1032 (b) refuses exactly where the erased program can compile.
**The claim "no list closes the class; compare the IL": the first half is right as evidence (three rounds, new forms each time), the second is too strong as written.** I found nothing in 0011, 0074 or the notes that refutes it or tried it. 0011 item 4 supports it: the erased reading exists already (no cerastes attribute registered, so its arguments are not parsed and instantiate nothing). But "what would close it" is unmeasured, and the text should say:
- it shows only ghost-against-erased differences as EDG reads both, not EDG against clang or gcc (bug 0034; 0011 states the same limit for tokens);
- the two ILs differ lawfully (instances made by contracts, positions, order), so a canonical form of what real code reaches is the real work; an error in the erased run must be a refusal;
- M5.0 should weigh it against comparing the VIR of the two runs with the contracts left out, which is what the encoder actually reads.
Write "the candidate, not measured", in `m5b.md` "Owed by M5" 6, `record-drafts.md` 13 and the status entry.

## 3. The close: findings
1. **Should fix. The results of the 115 programs are not on disk.** `internal/pending/m5b/s3/probes` holds 115 sources and no output; "none verifies a wrong value" rests on the state log. File one line per program (diagnostic, or accepted with its value). If the output is lost, repeat them without Silicon. Not needed for the landing.
2. **Should fix. 1036 says "each refused by cerastes, run": false for pragma lines.** The `push_macro`, `pop_macro` and `#define` lines (`prag2/`, 12 programs) are ACCEPTED. They are harmless: I compared the emitted Viper with the gcc binaries, and all 12 return the same value.
3. **Should fix. `record-drafts.md` 13 (6)** ("read as gcc reads it, and clang refuses the program") holds for the header's macros only. In a hand-written `[[...]]` clang and g++ both accept a `#pragma pack` line and ignore it (audit 3, item 2: 5 against 8). What protects cerastes there is question 1020's comparison, with a test: `tests/annotations/negative/two_readings_hash_line_inside.c`. Name it.
4. **Should fix. The status entry's "Not run" is incomplete.** Plan §4 asks for the final Part E "with every probe row". The events' reader (row Pc + A) ran in full at `26e955d4da`, in part at `6cf63d29dd`, not at the last tip; `run_tests.py` ran at the first tip only. The brief names the second, the draft neither. I accept both gaps: Viper, rejections and listing are identical at the three tips.
5. **Should fix. Part O's size is not reported.** Plan §8 stops the part past three times its measured cost (50 to 80 lines). The prototype was 119, so the stop did not fire at T-O. With the audits' fixes the net is 226 lines of code, 351 with comments (my count, `97334f0491..9a224d16f2`, ghost-declaration rules included): at the edge of 240. One line under "Deviations".
6. **Note.** "Each new test fails on its commit's parent" is true of the refusal files, not of every case (using-friend: 7 of 8), nor of all `-ok` files.
7. **Note.** `ext_intf.rst` was never built this session; GitHub's documentation workflow may be the first to do so. Look at it after the push.
8. **Note.** The handoff already states as done: `9a224d16f2` "on GitHub", `~/cerastes-m5b` on clang4 "gone", nothing running. Make each true before the commit. Still here: `m5b-box`, `m5b-fork-c`, `m5b-fork-o`, and `m/edg-suites` (23 GB).
9. **Note.** The missed advisor checkpoint before the assembly is listed (deviation 5). Its price shows: the wrong ruling on using-declarations (1035) was one of the tables' verdicts.

The rest of §9 is met: O and C landed (after the push), the 32-bit and other pairs counted (report 7, item 4), `m5b.md` ready, bugs 0032 to 0034 reproduced on unmodified upstream, no `expect:` line touched, the documents within their budgets.

**Beyond the question: does a contract-first instantiation verify a wrong program on `main` today?** I looked for forms the 42 probes leave out and read the encoder: `noexcept(...)`, `if constexpr`, bit-field widths and `alignas` are refused; a `case` value is encoded from its written expression. No hole found, by reading only.

## Checked / taken unverified
Checked: the fork's history and diffs, T5's and V3's results, the three audits, reports 6b and 7, the box report, the plan's §1, 2, 4 to 9, the drafts, the encoder at the places above.
Unverified: the 115 verdicts (but for the 12 above), the random programs' counts, the cleanup, M4.7's full check.

## Needs
None for the landing. For the close: the output of the 115 runs (finding 1).
