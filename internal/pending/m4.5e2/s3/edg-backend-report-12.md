# edg-backend report 12 (instance 11, Task 13: the encoder's fixes of audit round C-b), local

STATUS: F4, item 3 and item 4 done; W1 is FIXED ONLY FOR THE SPELLINGS THE FRONT END GIVES A VALUE FOR, NOT for the headline probes r50 and r18 (`p + (0 - 1)`): a question for the orchestrator is in section 1. The closed proof is in section 5 (filled in below when it ended).

## 1. W1: a constant negative offset (record item 1, question 512)

**Not fail closed for what is left: the function verifies vacuously (the requires is unsatisfiable, every caller fails its shape row); no caller can be told it is right.**

What the IL gives (probe n2 of lane build/e2s3-neg, 53 spellings, both modes; `--il_display` of n1.c read for `0 - 1`):
- The front end FOLDS: a literal (`-1`, `-1L`, `-2147483647`), an enumerator (`QM`), a `const` object (`cm`, `ccm`), `sizeof(int)` (to `4`), and a sign of a literal (`-(1)`, `-(int)sizeof(int)`, `-cm`, `-'a'`, `+(-1)`), `(int)-1`. These reach the encoder as `Const`, `Unary Neg|Plus` of one, or `Convert` of one.
- The front end does NOT fold an operator on constants in an attribute argument: `0 - 1` stays `enk_operation eok_subtract` over two `enk_constant` nodes (il display, no value field on it), `sizeof(int) - 8` is `4 - 8`, `~0`, `1 ? -1 : 0`, `-1 + 0`, `INT_MIN` (a macro, `-2147483647 - 1`), `3 / -1`, `1 << 3`, `(0 - 1u)`, `-(0 - 1)`.
- EDG's own evaluator `interpret_expr` (interpret.h) is unusable at back-end time: interpret.c:34099 returns FALSE when `!in_front_end`, and fe_wrapup.c:803 sets `in_front_end = FALSE` before `back_end()`. Not tried: it would need EDG state flipped from outside.

Change (encode.cpp, in the closed file `build/m4.5e2/edg/encode54.cpp`): `negative_constant_offset` now asks `front_end_integer_value` (new, about 35 lines, before it): the decimal value of a `Const`, a `Unary` `Neg`/`Plus` of such a value and a `Convert` of such a value; it is NOT an evaluator (no binary operator, no `?:`, no shift). A `Convert` passes the operand's value through even when it does not fit the target (`(unsigned)-1`, `-1u` are refused as negative: fail closed, a choice of mine that no record states; say if you want the range test back, which would accept them again as before). Before: only `Const` and `Neg Const`, under implicit conversions only; the spellings now also refused: `+(-1)`, `(long)-1`, `(char)-1`, `-(int)sizeof(int)`, `(unsigned)-1`.

After-table (lane build/e2s3-neg/n2.c, run.py; c23 | c++20), same in both modes except `QM` (C++: refused earlier by "an enumeration value as an array index"):
- REFUSED "negative constant offset": `-(1)`, `(int)-1`, `QM`(C), `cm`, `ccm`, `-1`, `(-1)`, `+(-1)`, `-1L`, `(long)-1`, `(char)-1`, `-1LL`, `-(int)sizeof(int)`, `-2147483647`, `-1u`, `(unsigned)-1` (q11), `-'a'`. (`-cm` has the value +1 and is accepted, correctly.) Table taken in two passes: the n2 run before the Convert pass-through edit; `-1u` is refused in both passes (a Neg of a literal) and `(unsigned)-1` only after it (q11 in prout, both modes).
- STILL ACCEPTED, negative value: `0 - 1`, `1 - 2`, `sizeof(int) - 8`, `~0`, `1 ? -1 : 0`, `0 ? 1 : -1`, `-1 + 0`, `0 + -1`, `(0 - 1) + 0`, `-1 * 1`, `(1 - 2) * 3`, `(int)sizeof(int) - 8`, `-(-1)`(value +1, fine), `INT_MIN`, `3 / -1`, `-5 % 3`(value -2), `-1 >> 1`, `!0 - 2`, `true - 2`, `(bool)0 - 1`, `QP - 2`, `cm + 0`, `'a' - 100`, `0 - 1u`.
- STILL ACCEPTED, value not negative (must stay): `2 - 1`, `0 + 1`, `n - n + 1`, `n - n - 1`(symbolic, the shape line's `0 <= k`), `-(0 - 1)`, `-(2 - 1)`(value -1: NEGATIVE, accepted: a left spelling).

Probes (lane build/e2s3-neg/{rout,prout,prout2}; "before" = the auditor's out/ on e2-j41): r50, r18: STILL ACCEPTED (`0 - 1`); `&p[0 - 1]` (q01), `owns(p[0 - 1])` (q02), `reads(*(p + (0 - 1)))` (q03): STILL ACCEPTED (verify vacuously). Quantifier and application argument site (`offset_argument_ok`): `&p[QM]` (C), `p + cm`, `p + (long)-1` refused with the argument text; `p + (0 - 1)` and `p + (2 - 1)` are refused anyway by check.cpp's "an element read under a quantifier whose pointer argument is not a pointer parameter" and `h0(p + (0 + 1), 1)` by "argument 1 of the application ... is a pointer the callee's reads names" (existing, not mine): so at that site every unfolded compound offset is already refused, including a non-negative one. r16, r17, r19 (the refused spellings) unchanged. r01 (`p + (n - n + 1)`) verifies unchanged; `p + (2 - 1)` and `p + (0 + 1)` as an atom base with `ensures` (q12, q13) verify.

QUESTION FOR THE ORCHESTRATOR (W1's headline): three ways, each beyond this task's rule "no constant evaluator of your own":
 (a) at an ATOM's base/element index only, refuse every offset that is a `constant_integer_tree` (constants and operators only, no variable) and is not a plain `Const`/`Neg`/`Plus`/`Convert` chain, as the quantifier-argument site already does through check.cpp: about 5 lines, fail closed, closes r50, r18, q01 to q03 and every spelling above, and refuses `p + (2 - 1)`, `p + (0 + 1)` (which q12 and q13 accept today) with a text that says "write the offset as a literal or a variable expression";
 (b) a small sign evaluator (+, -, *, unary, in 64 bits, "unknown" refused): about 25 lines, keeps `p + (2 - 1)` and refuses `p + (0 - 1)`: this is the evaluator the briefing forbids;
 (c) an EDG change that folds the constant operators of an attribute argument (stop and report; none made).
I recommend (a). I did not build any of them.

## 2. F4: an element atom against a written range (record item 9, question 511)
`finish_atoms`: the `ensures` partner test now also requires `atom_element_.count(o->atom) == atom_element_.count(st.atom)` (encode54.cpp about L17128 to 17134); when the pair has the same count and offset but different spelling `respelled` is already set, so the 511 text is the answer. Probes (before = auditor's out/, after = rout/, both modes): r39 (`owns(p[i])` against `owns_range(&p[i], 1L)`): verified -> REFUSED "names the same range of one element spelled differently"; r40 (`owns(p[0])` against `owns_range(p, 1L)`): verified -> REFUSED, same text; r38 (with `1`): refused as before. Added probes (prout): q15 (`owns(p[i])` against `owns_range(&p[i], 1)`) refused, q16 (the reverse) refused, q14 (`owns(p[i])` against `owns(*(p + i))`) verifies, q17 (`owns_range(&p[i], 1L)` both sides) verifies. The staged ptr_spec_elem_atom_get_set.c: in probe53 below, MATCH as before.

## 3. Stale homes and texts (item 3)
Changed (three texts, both gates; messages only, no tag or line moves):
 - encode.cpp L2972 (a row as the base of a range in a contract): "M4.5e2, decision 0064 item 1" -> "M8, decisions 0064 item 1 and 0065 item 1".
 - L3102 (an index that reads memory in a contract): "M4.5e2, decision 0060 item 1" -> "M8, decisions 0060 item 1 and 0065 item 1".
 - L15109 (an atom on a place other than `*P` ...): "(an atom on one element: M4.5e2 ...)" -> "(an atom on one element of a global, a member, a loaded pointer or the result: M8, decisions 0060 item 1 and 0065 item 1)".
 Grepped: no test or doc holds the old texts (tests expect tags and lines only).
Read and left (each true or a part not built yet): L178 to 182 (the old eok_padd texts, 0059 item 1), L2560 and 14890 (Part D), L2675 and 13398 (Part C, true when C4 lands), L5672 (a marker over rows: theme (e), M8 by item 1's last row, text still "M4.5e2": NOT changed, say if you want it), L6443, 18363, 22504, 22592, 30776 (H3, `owning(n)`), L8850, 8964, 16606, 20144 (gate-closed branches say M4.5e2, the gate-open branches already say M8), L10745 to 10779 (Part E), L13399 (the closed form's ordering text), L15182 (written atoms in an invariant: Part D), L22209 to 22259 (H1).

## 4. For the record: bool, enumerator and enumeration parameter as an offset (no change)
The offset of `p + e` in an atom is the subscript's rule (record item 2: "an enumeration or `bool` operand follows the subscript's rule"). Ran, both modes (rout r07, r08, r09, r49, r51, r52):
 - `bool`: `p + true`, `p + b` (a `bool` parameter), `p + false` verify in C23 and C++20; the offset is 0 or 1 (a `bool` is an integer type for the encoder). 
 - an enumerator (`p + E1`): C23 accepts (the front end gives it as an `int` constant), C++20 refuses "an enumeration value as an array index (write a cast to an integer type)" (an enumerator is of enumeration type there).
 - an enumeration PARAMETER (`p + e`): refused in both modes with the same text.
 This is exactly `a[e]`'s rule today; the auditor asked whether a `bool` should be refused: the record says "follows the subscript's rule", and the subscript accepts it.

## 5. Proof
(i) PROBES, local, on the lane at e2-j41 (il69 tree) + my encoder in probe form (both constants true), `cerastes verify <file> --std=<c23|c++20>` per file, 4 parallel: 
 - the auditor's r-set (57 files x 2 modes: `flock local-run.lock build/e2s3-neg/runset.sh`, 80 s wall, load 14): compared with the auditor's out/ (paths normalised): only r37 (text), r39 and r40 (F4) changed; r50, r18 unchanged.
 - probe53 (88 files, 172 runs, `flock local-run.lock bash build/m4.5e2/edg/run50.sh <lane> probe53 ... ` and `cmp50.py`): summary IDENTICAL to report 11's (`diff` of file, mode and verdict columns empty; MATCH / MISMATCH / WAITS counts unchanged: 13 MISMATCH + 2 WAITS in the lines that name them) and every output file identical to report 11's after path and time normalisation. So no file changed outcome, including the il68 -> il69 move of the tree.
 - pr (q01 to q17) and pr2 (s04 to s07): in sections 1 and 2.
(ii) CLOSED PROOF e2-edg54: see the end of this file.

(ii) CLOSED PROOF of refs/tmp/e2-edg54 (e5cb028e; e2-il70's tree + encode.cpp blob ff0b1784, both constants false; probe form e2-edg54p b3b63a67, never a commit candidate; both made by build/m4.5e2/edg/snap54.sh), local, `bash build/m4.5e2/edg/proof-local.sh e2-edg54 e54` (summary build/m4.5e2/logs/e54-proof.done, outputs lane build/e2s3-e54/): 
 - VIR self-test: "3974 lowering cases written, 686 rejection cases checked, 0 problems" (11 s local, load 7.5); the baseline's 7,476 files: 0 missing, 0 differ; 472 new files (236 new .vpr, the il-analyst's).
 - rejections: 2758 runs, 4221 lines, identical to build/e2s3-rejected-base.txt (17 s local).
 - regen: 7832 written, vprdiff 7832 identical, 0 differences, 0 unexpected (46 s local, load 6.4).
 - lane `git status --short` empty; constants: 1 gate-false, 1 lowered-false.
Times are local, with `uptime` as quoted. No other run was made. The probe form was not rebuilt on il70 (the probes ran on the il69 tree; none of the il70 changes touches the encoder).

## 6. The one cp
`cp build/m4.5e2/edg/encode54.cpp src/backend/encode.cpp` into the session worktree at the end: blob ff0b1784f68edaa632d629502808b625a4828e75 = refs/tmp/e2-edg54:src/backend/encode.cpp (the file was a25401c1 before; both constants false; formatted with the pinned clang-format, this file only). The il-analyst's next build sees it; it was built and proved only on the il70 tree in the lane, the session worktree's own tree may be newer than il70 (the lane is at e2-edg54, built, clean). Diff of the file: build/m4.5e2/edg/encode54.diff (71 lines).

## 7. Files and refs
refs/tmp/e2-edg54, e2-edg54p. Lane work: build/e2s3-neg/ in the lane (gen.py, run.py, runset.sh, n1.c, n2.c, r/, rout/, pr/, prout/, pr2/, prout2/, probe53-out/, probe53-sum.txt). Nothing left running.
