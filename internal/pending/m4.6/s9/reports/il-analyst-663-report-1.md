# il-analyst-663 report 1 (2026-12-20 ~13:55Z): rule P and the `requires` mirror built; STOP on 4 extra flips

## Outcome
- Built in `src/vir/check.cpp`: class `TrustedPointerEq` (anonymous namespace, before `Checker`; ~600 lines) and its call in `Checker::function` right after `atoms(f)`
  (condition `body == nullptr && !trusted_reason.empty() && !pure && !predicate && !lemma`). `src/viper/selftest_cases73.inc` (new, `git add -N`) + 2 lines in
  `src/viper/selftest.cpp` (include after cases72, `define_pe_cases()` after `define_mb_cases()`). No other file, `vir.h`/`lower.cpp` untouched. [R] `git diff --stat -- src`.
- Self-test: `build/cerastes-vir-selftest <scratch>`: "4732 lowering cases written, 1360 rejection cases checked, 0 problems" [R]. `scripts/format.sh --check`: 138 files conform [R].
  Frozen: `build/m4.6/s9/frozen/p/{cerastes,cerastes-fe,cerastes-vir-selftest,SHA256SUMS,README}` (SHA256SUMS verified OK).
- **STOP item (briefing step 3 rule): 4 tests flip beyond the two `old_loop_entry` ones.** [R] whole-suite no-Silicon regeneration with my binary
  (`scripts/regen_vpr.py --out build/m4.6/s9/il-analyst-663/regen -j 2`, 12380 expected, 12368 written) and `scripts/vprdiff.py build/m4.6/s9/base/vpr <regen>`:
  "12368 identical, 12 differences", all "only in base" = 6 tests x 2 modes:
  1. `tests/memory/old_loop_entry_given_plain.c`, `negative/old_loop_entry_given_equal.c` (pre-registered).
  2. `tests/memory/owning_field_bodiless_chain.c` (L21) and `tests/memory/not_invalidating_bodiless_chain.c` + `negative/not_invalidating_bodiless_chain_vacuity.c`
     (L19, the encoder's spliced `not_invalidating` equalities): tail "(an operand of no accepted form)". Cause: `a->b->x == old(a->b->x)` (pointer member `x` of the owning
     member `b` of `*a`, contract `requires(owns(*a))`): the place has a load step (`a->b`), so the record's output rule ("no further load") does not cover it, and it is not an
     input either (the `requires` holds a write-capable atom on root `a`). `a->b == old(a->b)` itself is accepted (designation).
  3. `tests/memory/negative/ptr_spec_result_add_bound_wrong.c` L20: `requires(cerastes_owns_range(p, n) && &p[1] != p)`: the MIRROR refuses a WEAK `!=` (tail
     "(a trusted `requires` may assert an equality, not a difference)"). In C `&p[1] != p` is always true (same base, offset 1), so the refusal is an over-rejection.
  Design-P's scan said the mirror flips 0; it missed this file (its `requires` was `&p[1] != p`, not a `b == a`).
  I changed nothing for these; options for the orchestrator/owner:
  (a) owning chain: accept as an OUTPUT a `Deref` whose place has load steps when every load step is through an `[[cerastes::owning]]` member / the root atom is an unguarded
      `owns` (the owning closure gives the function the cells; StructMember::owning, vir.h:212/264). Needs a decision-0055 reading of what `owns(*a)` covers; I did not build it.
  (b) amend the 4 tests to a single-level form (they were written for the chain).
  (c) for the mirror: accept a WEAK `==`-free `!=` between a pointer and `&p[k]`/`p + k` with the SAME base expression and a literal non-zero k (C and the model both say different).
  I recommend (a) for 2 (the idiom is the test's whole point) and (c) for 3; both are small in `role()` / `occurrence()`.

## What the rule does as built (every [R] below is in `check.cpp` `TrustedPointerEq`, read back and exercised by the 68 `pe_*` cases (37 refusals, 31 accepted) and by `build/cerastes verify <probe> --cerastes_verify_selftest=silicon_timeout`)
- Occurrence: ONE helper `is_occurrence(e)` (Binary Eq/Ne of two pointer operands) + `asserts(e)` (operator at positive polarity asserts: Eq) + `has_null_operand`; the
  classification (Value/Strong/Weak) uses only polarity and `asserts`, so orderings can be added in those two helpers (orchestrator's message of ~13:50Z; not added).
- Walk: `bool_core` at every node; `&&`/`||` keep polarity, `!` flips, Bool `?:` arms keep (condition Val), `Old` and `ReportAt` transparent, the `int` form `ToBool(Cond(c, BoolToInt, BoolToInt))`
  (what the encoder leaves when the clause reads no memory, `contract_truth`) treated as the Bool `?:`; every other node (atoms' place/count/offset, call/apply args, quantifier bodies,
  all of a,b,c,args) walked at Val. Guards of atoms are ordinary `||`/`?:` operands (`a == b || owns(*c)`: Pos, refused two inputs).
- Verdict as record + go-663: WEAK accepted; STATED (both operands a bare Formal/`old(Formal)` with an unguarded `requires` Owns/Reads atom with empty `via`, a string atom, or a range atom with zero offset and literal count >= 1; or GlobalAddr) accepted; STRONG
  designation (one Output, one Input) accepted subject to the chain rule; else refused with the tail of the briefing. Added tail (not in your list): "(it compares two results or stored pointers)" for two outputs. `requires`: STRONG or STATED accepted; WEAK -> "(a trusted `requires` may assert an equality, not a difference)"; VALUE -> value tail; the head text is the briefing's for both halves (reads oddly for a `requires`; a separate head would be a one-line change).
- Output: `Result`; `Field` chain on `Result`; `Deref(X)` (not under Old) where `atom_place` of a stand-in atom on X is covered by an unguarded `requires` `Owns` atom (same root and via, atom path a prefix).
  The place key of an output is `{tag, root, via..., path...}` built from `atom_place(stand-in Expr{Atom, Owns, a = X})` (no vir.h change).
- Input: Formal, Old(...), GlobalAddr, Null (as a `?:` arm), Field chain on Formal/Old(Formal), ElemAddr (any form) of an input with a clean index, pointer `?:` of inputs with a clean condition, and a `Deref` whose place root has NO `Owns`/`OwnsRange`/`OwnsBlock` atom in the `requires` (any guard). "Clean" = no Result and no read through a root that may be written. (So a load through a root held by `owns_range`, or by a guarded `owns`, is Unknown: refused "(an operand of no accepted form)".)
- Chain rule: each designation records its path of (node, polarity, child); two designations of one output are alternatives only if the first differing child sits under a `?:` (arms) or `||` at Pos or `&&` at Neg; the virtual root (clauses) and anything else refuses at the later comparison.
- `pure` Apply (direct or transitive, visited set): refused at the Apply's line at any position (also in a `requires`).
- Dedup per (node, polarity). Messages are one line; the reported line is the comparison's [R]: all 40 `reject_trusted_ptr_cmp_*.c` of test-mutator-663 present at ~13:55Z give the expected line on my binary (loop with the silicon_timeout hook), except the pins of earlier-refused forms (ensures_only_*: `unsupported_annotation` first; esc_*: other categories; `old_cpp.cpp`: the front end gives `unsupported_annotation_expression: enk_temp_init` for `cerastes::old(a == b)` so the rule is never reached: test-mutator's expectation `rejected cerastes-unsupported_expression @ L8` will not hold).

## Probes (session 8) on my binary [R] (`--cerastes_verify_selftest=silicon_timeout`)
pc.c: value tail at L6; pc_polar.c: two inputs at the `a == b` of the first conjunct; pc_polar2.c: the second clause's `a == b`; e1_and2.c: chain tail at `r == b`; e2_valout.c: value tail; e3_readsload.c: two inputs;
e6_toplevel.c: two inputs; req_ne.c: requires tail; pure_ne.c: pure tail at `eqp(a, b)`. e5_weak.c and e4_alias.c pass the checker (reached Silicon's hook: "did not finish within 0 seconds"), as designed (e4 is obligation H).

## Self-test cases (`selftest_cases73.inc`)
rc (refusals, each with the tail as `must_contain`): value (result ==, !=, `?:` condition, bool_to_int), two inputs (top, `||` arm, `!(a != b)`, `!!`, old, two polar forms, guard of an atom, reads-load), chain (`&&`, two clauses, `!(r != a || r != b)`, `?:` plus `&&` outside, member of result, owned load),
two outputs, unknown form (guarded owns load, range-owned load, result inside an input), unstated (one operand, live only, guarded, range of 0, `a + 1` beside ranges, ensures-only atoms), `pure` direct/transitive, requires (`!=`, `n == 0 || a != b`, `a != b || owns(*c)`, `!(a == b)`, value, pure).
lc (accepted, 31): weak x3, stated x6 (owns, reads/comparison first, asserted equal, literal range, global, old), designation x16 (result, negated, member of result, param member, `p + i`, old, `?:`, `?:` null arm, `||`, Bool `?:`, `!(r != a && r != b)`, `||` plain, owned load, `*pp == old(*pp)`, two owned cells, reads load), null comparison, designation beside weak, requires x4 (`a == b`, `!(a != b)`, stated `!=`, null).
They are NOT yet run through Silicon/run_tests.py (not run; the orchestrator schedules).

## Other findings / things not done
- No other kind of function with an assumed contract found: a bodiless `pure` is a checker error ("has no value expression"; `pure` + `trusted_reason` also an error, check.cpp ~2876); a lemma without a body is refused by `lemma_rules`/lower.cpp:33222; a getter is `pure`; a `noreturn` view has no user `ensures` but its `requires` is walked (mirror). A function with a body and a `trusted_reason` (lib != nullptr, encode.cpp:10228) is verified by lowering (`body == nullptr` decides), my condition requires `body == nullptr`.
- Not added (record's own limits): `owns(**pp)` stated, `n >= 1` stated, a `pure` Apply mapped to its atoms. `OwnsRange`-held loads are Unknown (record: "owns atom" only).
- Processes: none left (regen finished; `ps` shows only another agent's lint_viper). Scratch under `build/m4.6/s9/il-analyst-663/` (bin/, regen/, st/; 949 MB). State: `il-analyst-663-state.md`.
