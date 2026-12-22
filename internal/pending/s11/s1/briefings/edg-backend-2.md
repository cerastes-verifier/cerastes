# edg-backend (S11 session 1), phase 2: Part A's proofs

Read `$S/il-analyst-report-1.md` §3 and §5 (the line kinds, with their shapes) and record 0065 item 19 "Amended by S11"
(its five kinds). The il-analyst (`il-analyst-a`) is building Part A now; its frozen binary will be `$S/frozen/a1/` (README
last). Report `$S/edg-backend-report-2.md`.

**A. Now, before that binary is there:**
1. **`$S/tools/classify_va.py`**: given a base file and a new file (Viper), it decides whether every difference is
   accounted for: **no base line removed or moved** (the base's lines, minus those of kinds 2 and 4, are a subsequence of
   the new file's, in order), every added line of kind 1, 3 or 5, every changed line of kind 2 or 4 **checked against its
   base line** (kind 2: the base's guard with exactly the one conjunct `(R != B)` added; kind 4: the flattened `||`/`?:`/`&&`
   list of the base plus exactly the cell place's arm, disjunct or conjunct, with `!tk_` of the **same** tag). Positive
   identification: a line it does not recognize is a failure, never skipped. Every ghost named must be of a tag that has a
   `tk_` in that method, `B` that tag's variable or `hb_`, the field its type's. Kind 5 is counted apart: one in any of the
   38 programs or the 30 base self-test cases is reported at once. Output: per file the count of each kind and every
   unaccounted line; exit 1 if any.
   Its own tests: the 7 hand edits of `internal/pending/s11/planning/spike2/` must classify (say what does not and why: the
   edit script's text may differ from the lowering's), and at least 12 hand-made bad edits must each be refused (a base line
   dropped; two swapped; `!tk` missing in the cell place's guard, in an arm; another tag's `tk_`; an extra conjunct on a
   non-place line; `>= kt` changed; an `inhale`; a changed constant; a split that names no `B`; an added invariant without
   the guard; an `acc` at `write`).
2. **`internal/encoding.md`**: the loop-place paragraph (about line 673): what S11 changes (the cell place under
   `!tk_<tag>`, conjunct 4, the read chains' arms, `flag_follows` no longer returning early; the sentence "gets none: a
   fail-closed limit, M8" goes). In the file's own style; no line of history beyond what the paragraph already does.

**B. When the orchestrator says `$S/frozen/a1/` is ready:** (all with that binary, into `$S/a1/`)
1. the VIR self-test and its lint (new lint = `$W/scripts` as it is; base lint = `base-wt`'s): 0 problems, 0 refused by
   both; the changed cases against `$S/base/st` = the 30 of `$S/lists/va-selftest.txt` and the new `s11a_*`;
2. the full regeneration (`-j 2`) and `scripts/vprdiff.py` against `$S/base/vpr`: the differing programs = `va-list.txt`
   exactly, plus the new tests' own files; maps too; `classify_va.py` over every changed file;
3. the corpus lint over the changed files and the new tests' files, then over the whole regeneration, both lints: 0 refused;
4. `scripts/rejections.py --base` and `rejtexts.py`: no difference;
5. `scripts/format.sh --check`, `run_tests.py --check-headers`, `scripts/build_docs.sh`,
   `check_doc_examples.py --html build/doc`;
6. **§5's time rule** on the 38 programs and the changed self-test cases: each through Silicon on the base and the new Viper,
   back to back, one run at a time, wall seconds, the outcome compared with its `expect:` line. `new <= 1.5 x base + 10 s`;
   a program over it is run twice more on each side and the minima compared. A long test must stay under half its
   `timeout:`. Table `$S/a1/times.txt`. If the workstation's share makes this longer than 2 hours, say so before you start.
Everything unexpected is reported at once, not worked around.
