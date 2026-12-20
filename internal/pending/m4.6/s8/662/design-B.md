# Question 662: a pointer `==`/`!=` in a trusted contract's `ensures` (phase 1 design, il-analyst-662)

Evidence base: frozen binaries `$S/frozen/base/cerastes` (binaries only; its README did not exist when I probed, SHA256SUMS did),
probes in `$S/il-analyst-662/p/`, their kept Viper in `p/out/`, the suite scan in `$S/il-analyst-662/{scan2.txt,cand/}`.
`S=$W/build/m4.6/s8`, `W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`. [R] = read in code or output I
produced; [I] = inferred.

## 0. Summary and the decision this design needs first

1. The owner's literal rule (call it **L**: refuse every pointer `==`/`!=` in a bodiless trusted `ensures` whose two operands
   are not both shown, by the same contract, to be a cell's address) **flips about 40 existing tests** (verified -> rejected, error
   -> rejected), among them the natural idioms `int *id(int *a) ensures(r, r == a)` and the frame `*pp == old(*pp)`. No flip is
   pre-approved, so L is a STOP for the orchestrator and, I think, a question to the owner (he answered (a) on the text of
   pc.c alone). Under L `r == a` becomes inexpressible: a result has no atom that excludes one past the end. [R] section 5.
2. A narrower rule **B** closes exactly the reported hole and flips **2 tests**: a pointer `==`/`!=` is refused only where its
   truth value is **used as a value** (an operand of another operator, a `?:` condition, an argument), unless the contract also
   states the row's condition; a comparison that is **asserted** (a top-level `&&`/`||` conjunct, a `?:` arm, under `!`) keeps the
   model's identity (decision 0037 item 12) with no row. Why that is the right line: section 3. I recommend asking the owner to
   choose L or B with the numbers of section 5; the design below implements either (one switch).
3. Layer: **`src/vir/check.cpp`** (`Checker::function`, next to `atoms(f)`, line 3005). Its refusals reach the user as
   `error #cerastes-unsupported_expression` at the Expr's C line (`src/backend/encode.cpp:45118-45130` reports every
   `check_program` problem so) before lowering, with exit status 2, not 3. No new tag. No front-end change. [R]
4. Two further findings the orchestrator should put to the owner: (i) the **`requires`** of a trusted function has the same hole
   in the other direction (program `req_ne.c`, section 4.4); (ii) the existing pair `old_loop_entry_given_plain.c` /
   `negative/old_loop_entry_given_equal.c` uses the unsound form on purpose (section 5.2).

## 1. Where the rule lives

- The model: in a contract `==`/`!=` of two pointers is identity, no row, `lower.cpp:17617-17624` (`one_past_end` only when
  `cmode_ == CMode::None`, i.e. code and `check`; comment "in a contract `==` is identity in the model (decision 0037 item 12)").
  [R] Probe `p/pc.c` (bodiless `bool same(char *a, char *b) CERASTES_ENSURES(r, r == (a == b));`, hook run): the trusted
  method is
  `method f_same__1(p_a__0: Ref, p_b__1: Ref) returns (res: Bool) ... ensures (((res ? 1 : 0) == ((p_a__0 == p_b__1) ? 1 : 0)) ? 1 : 0) != 0`
  (`p/out/pc/pc.vpr:69-73`), tagged `// cerastes:trusted-contract declared here, defined in another unit`; no assert for the row.
  Probe `p/pc_use.c` (a caller of `same(&x[1], &y[0])` returning 1 on true, `ensures r == 0`): `verified (1 function; one translation
  unit: ...)` (`p/out/pc_use.log`). In C `&x[1] == &y[0]` may be true: a wrong verdict.
- Who sees the whole contract with the operands' types and knows the function is bodiless: `Checker::function(const Function& f)`
  (`check.cpp:2669`). It has `f.body`, `f.trusted_reason`, `f.pure`, `f.predicate`, `f.lemma`, `f.requires_`, `f.ensures_`, `contract_atoms(f)` (the
  atoms with `in_ensures`, `guards`, `atom_place`). The encoder's own site for a comparison (`encode.cpp:19842`) has `cx_.contract` but not
  the later clauses' atoms (a comparison before its atoms in clause order), and a refusal there would not cover a VIR built by the
  self-test; the encoder already refuses forms at the clause (decision 0052 item 2a) but that rule is an allow-list over a partnerless atom's
  result, a different hole.
- A bodiless function that nothing calls is never read ("A bodiless declaration that nothing calls is not read, ... it cannot reach a proof",
  0052 item 2a text), so it is not refused either; `pc.c` without the call in `main` emitted no `same` method ([R] first run of pc.c:
  only `f_main__0` in the Viper).
- A declaration that has a body elsewhere in the unit is not trusted: probe `p/pc_def.c` (declaration with the contract first, the definition
  after): the Viper has `method f_same__1` with no `trusted-contract` tag (`p/out/def/d.vpr:68`) and Silicon reports the body's own
  errors (`lifetime` at the body's `a == b`, line 17), i.e. the row of code applies. The rule keys on `f.body == nullptr`. [R]
- Tag and text: reuse `unsupported_expression` (the channel `check_program` problems already take). Proposed text, one line, no new
  `diagnostics.def` line: "a comparison of two pointers in the `ensures` of a function without a body whose result the contract
  uses as a value, with nothing in the contract that shows neither operand is one past the end of its object (record 0075 item 18;
  decision 0037 item 12)". The location is the comparison node's `loc` (the inner `a == b` of `r == (a == b)`), a C line (invariant 7). [I]
  for the exact column; the line is the comparison's.

## 2. Which functions

Applies to `f` with `f.body == nullptr && !f.trusted_reason.empty() && !f.pure && !f.predicate && !f.lemma` (positive
identification: a bodiless trusted contract, the same condition that makes `check.cpp:2928` accept the function at all).

| Kind | Treatment | Evidence |
|---|---|---|
| a user's bodiless declaration (reason "declared here, defined in another unit"; "trusted, never verified: declared in a system file"; the noreturn variant) | the target | `encode.cpp:10228-10236` sets exactly these reasons [R] |
| vlibc's routines trusted from a tag (`lib != nullptr`, `f->trusted_reason = lib->reason`) | **no exemption needed under B**: the six string contracts state `__r == __dest` / `__r == __s` only as a top-level `&&` conjunct (asserted); no other vlibc contract compares non-null pointers: stdlib's four are `__r == NULL \|\|`, `free`'s is a `requires` with `__ptr == NULL`; `memcmp`/`strcmp` compare ints; `__vlibc_bytes_equal` compares ints (`tests/vlibc/trusted_contracts.txt` lines for these, third_party/vlibc/include/vlibc/string.h:57-95). Under **L** an exemption is needed and it needs a new `bool` on `vir::Function` (vir.h, set at `encode.cpp:10228` where `lib != nullptr`): the reason text is free text and cannot identify a library routine. Justification for the exemption: record 0075 item 15 verifies each definition against its contract | [R] |
| the platform's allocation/deallocation views (`f->trusted_reason` at `encode.cpp:31663`; `malloc`, `calloc`, `free`, typed views) | contracts hold only `r == NULL \|\|` and `ptr == NULL \|\|`: null constants, exempt like every null comparison | [R] stdlib.h:45,48,75,78; trusted_contracts.txt |
| a `pure` function, a predicate, a lemma, a getter | not bodiless trusted (they have `pure_body` / a body); the rule does not apply to their own contracts. A pure body comparison reached **from** a trusted `ensures` is section 3.5 | `check.cpp:2870-2879`, 2928 |
| a function with a body (also one declared with the contract earlier in the unit) | not trusted; the body's comparison carries the row | p/pc_def.c [R] |

## 3. Which comparisons

### 3.1 The comparisons the rule looks at

A `Binary` node with `bop` `Eq` or `Ne`, `a->type.is_ptr() && b->type.is_ptr()`, and **neither operand `Expr::Kind::Null`**: exactly the
exemption lowering makes (`lower.cpp:7545`: `e.a->kind == Null || e.b->kind == Null` returns without a row). A comparison with a
null constant has no row in code either, so it stays free. A `?:` with a null arm is not `Kind::Null`; lowering draws its row, so the
rule looks at it too. [R]

### 3.2 Why asserted comparisons keep identity (the line L draws too far)

Let a trusted contract be a claim about a real C function; the model reads its `==` as identity. The model may only know *less* than C
knows where it uses a contract's truth: sound iff (C-meaning of the contract) implies (model meaning).
C-equal pointers need not be identical (one past the end of A and the start of B), but C-different pointers are always
model-different. So a comparison occurrence is a problem exactly when the real, honest function can satisfy the C reading and violate
the model's: **a positive `==`** (or `!(a != b)`) read as C-equality, and **any occurrence whose truth value is reflected into a value**
(`r == (a == b)`: an honest `return a == b;` violates the model's reading, with no dishonesty anywhere: `p/pc_use.c`).
For an asserted identity (`r == a` returning the argument, `*pp == old(*pp)` leaving a cell alone, `r == (c ? a : b)`) an honest
implementation *is* the same pointer, so the contract holds in both readings; only a perverse implementation (returns a C-equal alias
into the adjacent block) separates them, and that is the author's claim, like any other trusted `ensures` (decision 0012 item 1).
B refuses the first class (honest violations) and leaves the second to the obligation of trusted contracts, which the record must say
in one sentence. **This is the judgement the owner should confirm**; his sentence is literal (L).
Under L the rule refuses the second class too unless its condition is stated; it is stated for neither the result nor, in the frame
idiom, a loaded pointer (section 4).

### 3.3 Assertion position, as a positive form (rule B)

Walk each `ensures` clause expression from its root with a flag `asserted`. Start `asserted = true` at the root.
- `bool_core` peels `ToBool(BoolToInt(x))` (`vir.h:1699`, `vir.cpp:2284`); a bare `ToBool`/`BoolToInt` elsewhere sets `asserted = false`.
- `Binary(LAnd|LOr)`: both operands keep the flag. `Unary(Not)`: its operand keeps the flag. `Cond(a, b, c)`: `b` and `c` keep the flag,
  `a` (the condition) gets `false`.
- A pointer `Eq`/`Ne` (3.1) with `asserted == true`: accepted (identity, no row).
- With `asserted == false`: accepted only if **both** operands are stated (section 3.4); else refused at the node's `loc`.
- Every other node kind: all children (`a`, `b`, `c`, `args`) are walked with `asserted = false`. This includes `Binary` of any other
  operator, `Apply`/`Call` arguments, a `Forall` body, `Old`, `Convert`, `Field`, `Deref` operands. Anything not named as asserted is a value:
  fail closed. [I] (the walk is new code; the node kinds are `vir.h:493-692`).
`Cond` arms of pointer type (`r == (c ? a : b)`) are operands of the comparison, hence `asserted = false` for their subtree; a comparison
nested inside such an arm (`(a == b ? p : q) == r`) is in a `Cond` condition, so a value: refused. Correct.

### 3.4 "The row's condition is stated": the operand forms I can identify exactly

The row (`lower.cpp:7541-7565`) is `!(a != null && b != null && block_of(a) != block_of(b) && (offset_of(a) == len(block_of(a)) || offset_of(b) == len(block_of(b))))`:
neither operand may be one past the end of a block different from the other's. It is closed when **both** operands are excluded:
decision 0037 item 12: "Two `owns` or `reads` atoms exclude one past the end (`offset_of(p) < len`)"; with an excluded operand A and an
excluded operand B, C-equal addresses name one cell, so one object, so model identity equals C equality. One excluded operand is not
enough (the other may be the one-past-the-end address of the block before it). Identified forms, for an operand `x` of the comparison:
- (S1) `x` is `Formal(i)` or `Old(Formal(i))`, and the same function's `contract_atoms(f)` holds an **unguarded** (`guards.empty()`) atom `s` in
  the `requires` **or** the `ensures` with `atom_place(*s.atom)` rooted at `Formal(i)`, `via` empty, kind `Owns` or `Reads` (any member path). A
  `requires` atom suffices: the callee's `ensures` is only reached after the caller proved it; a parameter and its block's `len` never change.
- (S2) the same with a range atom (`OwnsRange`/`ReadsRange`) on `Formal(i)` whose `string_atom` is set (`cerastes_string`: count `strlen + 1 >= 1`),
  or whose count node is a `Const` of value >= 1 and whose offset (`range_offset`) is absent.
- (S3) `x` is a `GlobalAddr` (the object's own address: offset 0, `len >= 1`).
Everything else is "not stated": `live` (it allows one past the end: 0037 item 12 says so), `OwnsBlock` (size may be 0), a range atom with a
variable count (even with `requires n > 0`: I would accept `n >= 1`/`n > 0` as a top-level conjunct on the count `Formal` as a later extension),
a guarded atom (`c ? owns(*p) : reads(*p)`, `p == NULL || owns(*p)`), the `Result` (no atom on a result: record 0037 item 15 "an atom on
`*result`" is refused; `owns_block(r, n)` aside), a loaded pointer `*pp` (an atom `owns(**pp)` has `via` = load; excluded here; limit),
`p + i`, `&p[i]`, a member address, an `AddrOf`. Each refused form is a listed limit, fail closed, home M8. I looked for such users in the suite
(section 5): no test needs one of them to verify under B.

### 3.5 Through a `pure` function, a quantifier, a getter

- A pure function's body comparison is **identity with no row, too**: probe `p/pure_ne.c`
  (`CERASTES_PURE bool eqp(const char *a, const char *b) CERASTES_REQUIRES(cerastes_reads(*a) && cerastes_reads(*b)) { return a == b; }`
  and a bodiless `same` with `ensures(r, r == eqp(a, b))`): the Viper function is
  `function pf_eqp__0(...): Bool requires ... requires offset_of(p_a__0) < len(block_of(p_a__0)) ... { ((p_a__0 == p_b__1) ? 1 : 0) != 0 }`
  (`p/out/pure_ne/pure_ne.vpr:28-45`), no assert; and `same`'s ensures applies `pf_eqp__0` (line 91). So the hole is reachable through
  a pure function. Its own `requires` can state the condition (`reads(*a) && reads(*b)` gives `offset_of < len` as function
  preconditions, lines 34 and 39), and the application is guarded by it in the trusted `ensures`, so that program is sound; the same
  body without the `reads` atoms is the hole. [R] vpr lines cited.
- Rule: an `Apply` node in the `ensures` whose callee `g` (transitively through `g->pure_body`'s `Apply` nodes, and through a `Forall`'s
  inlined body) holds a non-null-constant pointer `Eq`/`Ne` in `g->pure_body` is a **value** unless `asserted`; refused when not
  asserted (no "stated" escape: the operands are `g`'s formals, which the rule does not map; limit, M8). Cycle guard: visited set.
  [I]: I did not probe a quantifier helper (`cerastes_forall`); its body is inlined as `Forall.a` and reached by the generic walk with
  `asserted = false`, so a pointer comparison in it is refused (fail closed).
- A getter/instance (`Instance`, `Unfolding`) cannot stand in a bodiless contract (0069 item 4: "ONLY ... a function with a statement body",
  `vir.h:660-667`). [R] comment.
- Under `old`: `old(a) == b` is the same comparison with `Old(Formal)` peeled (S1). An `old(*pp)` is a loaded pointer: not stated. [I]

### 3.6 `ordering` and `PtrDiff`

`p <= r`, `p < q`, `q - p` carry their own rows in an annotation (record 0065 item 7; `f__wf` asserts the one-object row: probe on the
repo's own test `tests/memory/negative/ptr_spec_diff_no_order.c`, `p/out/ord/d.vpr:130`, `assert (facts) ==> ((q != null && p != null) && block_of(q) == block_of(p))`,
category `pointer-comparison` at the clause). Out of this rule.

## 4. The requires side, and the alternative mechanism

### 4.1 `requires` of a trusted function: the same hole in the other direction (not in the owner's sentence; not built)

A trusted `requires(a != b)` is an obligation the caller discharges with the model's identity; C-equal pointers into adjacent blocks satisfy it
in the model and violate it in C. Probe `p/req_ne.c`:
```c
int differ(char *a, char *b) CERASTES_REQUIRES(a != b) CERASTES_ENSURES(r, r == 1);
int f(void) CERASTES_ENSURES(r, r == 1) { char x[1] = {0}; char y[1] = {0}; return differ(&x[1], &y[0]); }
```
Output: `verified (1 function; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)`
(`p/out/req_ne.log`). If `differ` is the real `return a != b;`, the real call may return 0. A verified function's `requires` is not the same
hole (its body's uses carry rows or atoms). Question for the owner: extend the rule to trusted `requires` with `!=` (and `==`)? A `==` in a
`requires` is the dual: the caller proves model-equality, which implies C-equality: sound. So only `!=` (value or asserted), refused unless stated. [I]

### 4.2 Alternative mechanism W (not recommended now)

The established mechanism for `p - q` in a contract is a row in the contract's well-formedness method `f__wf` proved from the requires and
the preceding conjuncts (record 0065 item 7; `ptr_spec_diff_no_order.c` expects `error pointer-comparison`). The same row for `==` in a
bodiless contract (`lower.cpp:17621`: also when the clause belongs to a bodiless non-pure function) would let Silicon decide the condition
instead of the identification of 3.4 (any stated fact, `n > 0` included) and report an `error pointer-comparison @ clause`. Costs: a lowering
change (the asserted/value classification needs a clause pre-pass there too), an extra `assert` in the `__wf` of every affected program (an
existing program's Viper changes: a STOP per program), and a Silicon-dependent verdict (a timeout is a wrong "not refused" only as a missing
error, never a verified wrong program, but the diagnostic is then an error, not a rejection). I recommend R (this design) now and W as an M8
refinement.

## 5. The suite's impact

Method: `scan2.py` over `tests/` and `doc/` (every bodiless declaration whose `ensures` has an `==`/`!=` not against a literal, `NULL`,
`nullptr`), 184 hits, 194 candidate files run through the frozen base with the Viper hook (`cand/vpr`), `vscan.py` over the trusted methods'
`ensures` (Ref-typed `==`/`!=` between two non-null terms: a lower bound, it misses `loc(...)` forms and has false positives from atom
expansions), then reading the declarations. The exact count is a phase-2 measurement (section 7).

### 5.1 Under L (the owner's sentence): about 40 test files change verdict

Verified positives (verified -> rejected): `tests/vlibc/vlibc_alloc_pick.c`; `tests/memory/`
`bodiless_retarget_tied`, `bodiless_owns_two_tied`, `owns_block_load_two_tied`, `owns_block_load_bodiless_tied`, `owns_block_load_formal_and_load`,
`cell_store_then_read_and`, `cell_store_then_read_cond`, `cell_store_then_postfix_and`, `heap_call_results_many`, `matrix_member_split`,
`ptr_spec_result_add`, `owning_field_bodiless`, `owning_field_bodiless_chain`, `old_loop_entry_given_plain`; the doc example
`doc/modules/ROOT/examples/memory/pointer_arithmetic_contract_error.c` (`r == p + i`, an expected error). Negatives (an expected error -> rejected):
`tests/vlibc/negative/vlibc_alloc_pick_wrong_free.c`; `tests/memory/negative/`
`cell_store_then_{read_and,read_cond,postfix_and}_wrong`, `matrix_member_split_wrong`, `matrix_member_split_cell_wrong`,
`ptrptr_store_havocked_lifetime`, `ptrptr_owns_inner_alias`, `ptrptr_owns_inner_caller_unowned`, `bodiless_owns_two_untied`,
`call_beside_access_heap_alias`, `call_two_heap_calls_alias`, `heap_guard_inner_caller`, `heap_guard_member_caller`,
`owns_block_load_bodiless_pathpartner`, `owns_block_load_formal_and_load_same_block`, `owns_block_load_two_tied_same_block`,
`owning_field_bodiless_chain_untied`, `owns_block_global_bodiless_pathpartner`, `struct_chain_contract_self_loop`, `ptr_spec_result_add_bound_wrong`,
`ptr_spec_offset_struct_addr_bound_wrong`, `restrict_body_callee_arg`, `restrict_body_callee_pointer`, `old_loop_entry_given_equal`.
Not read by hand to the end (could be encoder-rejected first, which leaves them unchanged): the `reject_*` files whose comparison the encoder
refuses before `check_program` runs (`encode.cpp:45103`: "if (reported_count() != 0U) return;" precedes `check_program`), e.g. every
`reject_contract_qualifier_*` and `reject_bodiless_*` (decision 0052 item 2a), `lit_reject_defarg_decl`. I did not run the base on each negative;
a phase-2 regen over the whole suite gives the exact set. The vlibc string contracts (`third_party/vlibc/include/vlibc/string.h`) would also
fail without the flag. `tests/vlibc/trusted_contracts.txt` itself does not change.

### 5.2 Under B (recommended): 2 files change verdict, both deliberately unsound

- `tests/memory/old_loop_entry_given_plain.c` (`expect: verified`): `bool eq(const int *x, const int *y) CERASTES_ENSURES(r, r == (x == y));`
  called as `eq(q, a + n)` with `q` a separately owned cell and `a + n` the one-past-the-end address of `a`'s range: it **is** the pc.c
  hole (its pin: "another says whether it is the slot after the range"). Rejected under B and L.
- `tests/memory/negative/old_loop_entry_given_equal.c` (`expect: error permission @ L27`, twin of the above): the same `eq`.
  Both are expectation flips (verified/error -> `rejected cerastes-unsupported_expression @ L14`/the twin's line). They cannot be repaired by
  adding atoms to `eq`: the call passes `a + n`, which no atom excludes, and the point of the pair (a loop owning `*q` with `q == a + n` told by a
  trusted callee) is the unsound premise itself. The pair needs another premise (a callee `get2(int *a, int n)` that *returns* `a + n` as a fact
  `r == a + n` under `owns_range` would be asserted, hence B-accepted, and still states the claim). Orchestrator: STOP, ask the owner.
No other test has a pointer comparison in value position in a bodiless `ensures`: the nulls (`live_null_required.c`: `r == (p == NULL)`) are exempt;
`restrict_body_callee_arg.c:50` (`x != &g || *x == 2`) is an asserted `||` operand; `matrix_member_split.c`'s `r == (c != 0 ? a : b)` compares
ints in the condition. [R] from `scan2.txt` heads (listed above) and `cand/hits.txt`.

## 6. The tests I propose

C pins (test-mutator writes them; each `rejected cerastes-unsupported_expression @ L<comparison line>`, modes c23 and c++20 unless noted).
Refused (twins of the accepted forms below):
1. `bool same(char *a, char *b) CERASTES_ENSURES(r, r == (a == b));` (pc.c; called from `main`, else nothing is read).
2. `r == (a != b)`; 3. `r != (a == b)`; 4. `?:` condition `ensures(r, (a == b) ? r == 1 : r == 0)`; 5. argument/operand `(r == 0) == (a == b)`.
6. one operand excluded only: `requires owns(*a)` and `r == (a == b)`; 7. `live(a) && live(b)`; 8. `owns_block(a)`/`owns_block(b)`; 9. `owns_range(a, n) && owns_range(b, n)` (n not >= 1
   literal); 10. a guarded atom `(c ? owns(*a) : owns(*b))`; 11. operand `old(a)` with no atom; 12. loaded pointers `r == (*pp == *qq)`; 13. through `pure`: `r == eqp(a, b)`
   with `eqp` as in pure_ne.c (also the transitive: `eqp2` calls `eqp`); 14. a `?:` pointer operand with a comparison nested in an arm's
   condition.
Accepted (each a must-verify with a must-fail twin that makes the claim wrong, so the contract is not vacuous):
a. `requires(owns(*a) && owns(*b)) ensures(r, owns(*a) && owns(*b) && r == (a == b))` + a caller that distinguishes two locals (`check(!same(&x, &y))`); twin
   `check(same(&x, &y))` fails. b. string atoms `cerastes_string(a) && cerastes_string(b)`. c. range atoms with a literal count (`owns_range(a, 2)`). d. `reads`
   atoms. e. one operand `&g` (S3) with the other `reads`. f. a null comparison `r == (p == NULL)` (the existing `live_null_required.c` is the error twin
   of the verify form: add the positive). g. an atom placed *after* the comparison in clause order still counts (atoms of the whole contract, either half, unguarded): pin it as a must-verify; h. asserted: `id` (`r == a`), `r != a` in an `||` arm, `r == (c ? a : b)`, `!(r != p)` with atoms
   (the existing tests cover these: name them in the record, no new file) and a bodiless declaration with the *same* contract as pc.c plus a body
   (pc_def.c) is not refused by this rule (its own error is the body's `lifetime`/`pointer-comparison`).
Self-test rejection cases `rc` (`src/viper/selftest_cases73.inc`, registered in `selftest.cpp` by one `#include` after line 1598 and one `define_...()` call after line
2049): the refused programs 1, 2, 4, 5 (`must_contain` = a fixed fragment of the message), 6, 7, 13; `lc`-style accepted programs (a build that must pass
`check_program`) for a, b, c, f and the asserted forms (`r == a` with no atoms accepted under B; refused under L: a case that flips with the switch).
Doc (invariant 8): the page on trusted contracts (`doc/modules/ROOT/pages/memory.adoc` / annotations) gets one paragraph and one example with `expect:` lines
(the pc form refused); record 0037 item 12 and record 0075 get an amendment (invariant 6: the record before code).

## 7. Phase 2 plan (if the orchestrator says go)

- `src/vir/check.cpp`: one new method `pointer_equality_rules(const Function& f)` called from `Checker::function` after `atoms(f)` (line 3005),
  guarded by 2's condition; ~120 lines (the walk of 3.3, the helpers of 3.4/3.5). `std::map<const Function*, bool>` memo for pure bodies.
- `src/vir/vir.h`: only under L (a `bool library_trusted {false}` on `Function`; `encode.cpp:10228` sets it; `check.cpp` skips such a function): assign these files if L.
- `src/viper/selftest_cases73.inc` (new) + `selftest.cpp` registration (2 lines). No `src/backend` change under B or L (the flag set under L is one line in
  `function_of`, edg-backend's file).
- Measure: after the build, `scripts/regen_vpr.py` over the suite into a private dir and `scripts/vprdiff.py` against `$S/base/vpr`: the files that lose their Viper are the
  flips; under B expect exactly 2 (section 5.2). I need a queue slot for that (2 verifier runs is my share; regen at `-j 2`).

## 8. Decisions I need

1. L or B (section 0; recommended B; the owner's text is L; flips 40 vs 2). If L: also the `Function` flag (vir.h, encode.cpp:10228).
2. The old_loop_entry pair (section 5.2): both flip under any rule; who rewrites them and how (STOP: not mine).
3. Trusted `requires` with `!=` (section 4.1): ask the owner; a program is ready (`p/req_ne.c`).
4. Whether the "stated" forms (S1 to S3) are enough as a first slice (a later `n >= 1` extension, the loaded pointer `owns(**pp)`, `OwnsBlock` sizes: M8).
5. Record numbering/text for the rule and the one-sentence obligation of trusted contracts (the orchestrator's: 0075 item 18 is my placeholder).
