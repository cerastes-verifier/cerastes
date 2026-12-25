# Audit LL2: re-read of the lint's fixes after Audit LL (l5 `623ec06b51` to l6, lint sha256 7603c981; 2026-12-25)

**Verdict: nothing blocking today; hole 2 is closed, hole 1 only in part. Two late-freeze texts still pass the lint and verify in Silicon, `s9.md` does not admit them, and the guard it names (`frozen_rules`) cannot see them or the admitted one. Close or admit them before Commit 2, whose casts make the source forms writable.**

[R] = output I produced or code I read; [I] = inferred. Probes: `p1.py`..`p15.py` (his, rerun), `q1.py`..`q9.py` (mine), outputs in `out/`, Silicon in `sil/`. Line numbers: `scripts/lint_viper.py` at l6.

## Blocking
None. No source program reaches either text today: `(int *)` over a `const` object is refused (`unsupported_expression`, my probes `c/z1.c`, `c/t1.c`) [R], and each text also takes a lowering or builder that places the freeze too late.

## Should fix
1. **`_initialization_problem` (12617): a freeze behind a store through a conditional address passes.** [R] The lowering writes `*(c ? &a[1] : &o) = 9` as one temporary bound in both branches of an `if` (`t__6 := loc(block_of(v_a), ..+1)` / `t__6 := v_o`). A binding that starts `loc(` is let through, and `m.root` then takes the LAST binding in the text, so the store is not counted.
   Real output (`v/br.c`) with the pointer's target changed to the `const` array and the freeze moved behind the store: lint clean, Silicon "finished verification successfully" (`sil/br_arr_late`); freeze in its place: 1 error (`br_arr_control`). A structure leaf passes the lint too (Silicon not run). A whole object (`t := v_k`) is refused.
2. **The same function: `zero_arr_*` is skipped (`continue`), so an element that only the fill wrote counts as never stored.** [R] `const int a[3] = {1};` emits the fill and one store of `a[0]`; a forbidden `a[2] := 9` in front of the freeze passes, in a structure's array member too, and so does a second fill. Silicon: `sil/zf_late` verifies, `zf_control` has 1 error.
   **Fix for 1 and 2**, prototyped in memory (`q5.py`): (T) a temporary bound to an address of the local is bound once and its root is the local; (Z) one fill per array, in front of its stores, and elements stored in the order 0, 1, 2 .. (array designators are refused, so an initializer writes a prefix).
   527 emitted texts with a freeze: 0 refused; the three late texts tried are refused, their controls pass. Left after (Z): the forbidden store into exactly the next element (`a[1]` after `{1}`); that belongs in the admission.
3. **`s9.md`, "A freeze in the wrong place", is not exact.** [R]
   - "the one text here that fails open" and "Behind any other second store the lint refuses it": false by 1 and 2. "without an initializer" is too narrow: a partly initialized array has such cells.
   - "`check_program` (`frozen_rules`) is the guard in front of it": no. By reading: `lower_program` (`lower.cpp` 39544) runs `check_program` on the VIR BEFORE the lowering, so a fault of the lowering comes after it. For a builder's fault, `writes_into` (`check.cpp`) accepts any `Store` whose address is `&v` under member and element steps:
     `Decl a; Store a[2]` with the user's store as the freezing statement passes, since an initializer's store has the same shape. It does refuse a call, a jump, a nested block and an address handed out before the freeze. No `cof_rej_*` case has a second store. I did not run such a VIR program.
   - What really stands there: `place_freeze` (`encode.cpp` 19486), which picks only among the declaration's own statements; the lowering's `freeze` directly behind the marked statement (`lower.cpp` 23921); and the must-fail tests.
   - Record 0078 line 117 ("are closed by rules") needs the same correction.
4. **No fixture or mutant covers 1 or 2**, so "no survivor" does not speak to them: `freeze-moved-down` moves a freeze only behind uses that a text already has. Add the two texts as fixtures, and with Commit 2 two must-fail tests: a cast's write into a zero-filled element, and one through a `?:` address.

## Notes
5. `_lint_vpr_once` (26685) drops from `decls` every declaration with a pinned method's NAME, not the method alone: a bodyless `function fz_arr_int`, a `predicate` or a `domain` of that name passes (base: refused). Fail closed: Silicon reports "duplicate identifier" (`sil/dupname`, function). Already so in l5. Fix: filter by `is_pinned_freeze`.
6. A store hidden in a one-line `if (..) { .. }`, split over two lines, or behind `;` is not counted. The emitter writes none of them; the base passes them too.
7. A row before a frozen local's exit with an extra disjunct about another local is rewritten to `write` and that disjunct is not read. An `assert` only; the base passes it.

## Answers
- **(1)** His 15 probes rerun [R]: every text of his holes 1 and 2 is refused; what passes is unaltered or equivalent text and what he or `s9.md` lists. Late freezes tried: plain, through a temporary, a named pointer, a block of its own, a structure leaf, an array element, a scalar and a structure parameter's copy, on two edges of a switch (`q9.py`): refused, but for 1, 2 and 6.
  Hole 2: 147 new texts of freeze, row, exit, exact row, liveness row and call (`q4.py`): 16 pass, 14 equivalent and 2 the admitted loop row over fewer slots.
- **(2)** By reading, no rule of l6 is looser than l5. 7367 mutants of 126 texts (of 310; stopped by time): one accepted that l5 refused, an unrelated `assert` that l5 misread as an exit's row: harmless. 1434 mutants of 101 base programs: none accepted that the base refuses. No crash of l6. The pinned methods hide nothing but note 5.
- **(3)** See 3. The other sentences of the entry agree with what I saw.
- **(4)** None found: 527 emitted texts pass `lint_freezes`, and my own programs with a freeze that compiled (10 files) pass the whole lint. One file of mine (`c2/r2.c`) never compiled, so its shapes are not tested.

Not run: the suites, `lint_mutate.py`'s own lane. Verifier runs: 5; the regeneration hook starts Silicon and kills it at once. None left running.
