# Question 662, redesigned by polarity and operand role (il-analyst-662b, design only)

`S=$W/build/m4.6/s8`, `W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`. Binaries: `$S/frozen/base/` (tip 07708f61).
Probes: `$S/il-analyst-662b/p/*.c`, logs and kept Viper in `$S/il-analyst-662b/out/` (cited as `out/<name>.log|.vpr:<line>`).
Predecessor: `$S/il-analyst-662/design.md` (cited as "pred."). [R] = read in code or output I produced this session; [I] = inferred.
Nothing outside `$S` was edited. 13 Silicon runs in all (2 at a time), all finished, no process of mine left.

## 0. Outcome

1. The predecessor's rule B is unsound exactly where the orchestrator found: it treats an operand of `&&`/`||` or an arm of `?:` as
   "asserted" whatever its polarity and whatever it compares. Reproduced: `orch-662/pc_polar.c` and `pc_polar2.c` copied to
   `p/`, both `verified` on `frozen/base` (`out/pc_polar.log`, `out/pc_polar2.log`; trusted method `out/pc_polar.vpr:121`,
   `out/pc_polar2.vpr:121-122`).
2. The right criterion is soundness of the model's reading of the contract against C's, per occurrence (section 1): for a trusted
   `ensures` E, the model reads each pointer `==` as identity (stronger than C: C-different implies model-different, model-identical
   implies C-equal). E's C reading must imply E's model reading. That holds for an occurrence iff E is **antitone** in it
   (a *weak* occurrence), or the two readings coincide there (both operands shown not one past the end: a *stated* occurrence), or
   the occurrence is an identity **promise about an output** (a *designation*, where the model's reading is the contract's meaning
   and the author's obligation is that the function really returns/stores that pointer). Everything else is refused.
3. **The rule P** (section 2) classifies every non-null-constant pointer `==`/`!=` of a bodiless trusted `ensures` by polarity
   (weak / strong / value) and operand role (output / input), accepts weak ones always, stated ones always, and *designations*
   (strong, exactly one operand an output, the other an input, at most one such equality per output term on any `&&` chain);
   it refuses the rest. It closes both orchestrator probes and every escape I tried (section 3), except one residual that no
   syntactic rule can close and that the owner must accept or reject by name (section 3.4: "the alias obligation").
4. Suite impact (section 4): under P exactly **2 tests** flip, the `old_loop_entry` pair (both expectation flips: STOP, an owner
   matter); no doc example and no vlibc contract changes. Under the owner's literal rule (call it **L**: refuse unless the row
   condition is stated; designations then become inexpressible, `r == a` included) about **40** tests flip (pred. section 5.1;
   I correct one entry: `restrict_body_callee_arg.c`'s `x != &g || *x == 2` is weak and does not flip under any rule).
5. Trusted `requires` is the mirror image (section 5): the same classification with the roles reversed; the suite has no trusted
   `requires` with a non-null pointer `!=`, so the mirror rule flips 0 tests. Not to be built unasked.
6. Two decisions go to the owner (section 8): L or P (with the alias obligation), and the requires mirror.

## 1. Soundness criterion, and why polarity and role are the right axes

A trusted contract is the author's claim about the real function. Write E_C for E read with C's `==` and E_m for E read with
the model's identity. Per pair of pointers: model-identical implies C-equal (`m <= c`); C-different implies model-different.
The caller assumes E_m; the real function satisfies E_C; the verifier is sound at E only if E_C implies E_m on every state the real
function can reach, including states where two blocks are adjacent (`&x[1]` and `&y[0]`).

- **Weak occurrence** (the occurrence is `!=` at positive polarity, or `==` at negative polarity, or `!(a == b)`, with polarity
  defined through `&&`, `||`, `!` and the arms of a `?:`): E is antitone in it. A larger `c` only falsifies more, so E_C implies E_m.
  Sound with no condition, no matter which operands. [I, a monotonicity argument; probe `p/e5_weak.c`: `ensures(r, r == 1 || a != b)`
  with the caller `w(&x[0], &x[0])` verifies `r == 1` (`out/e5_weak.log`: verified), the twin with distinct objects does not
  (`out/e5_weak_twin.log:1`, `postcondition ... may not hold`). Both readings agree: the same pointer is C-equal.]
- **Strong occurrence** (`==` at positive polarity, `!=` at negative): E is monotone increasing in it. E_C can be true with `c` true,
  `m` false (adjacent blocks): E_C does not imply E_m. Two ways out: *stated* (below), or a *designation*.
- **Value occurrence** (the comparison is an operand of another operator, the condition of a `?:`, an argument, under a `Forall`
  or an `Apply` body): E is not unate in it. `r == (a == b)` is the reported hole (pred. section 1, `out/pc_polar.vpr` family).
  Reading roles does not rescue it: `p/e2_valout.c` has `*out == b && r == (a == *out)` with `*out` an owned cell (an output) and
  `b`, `a` inputs; an honest `*out = b; return a == *out;` satisfies E_C; the caller derives `r <=> a identical to b`; the program
  `h(&y[0], &x[1], &c)` then verifies `r == 0` while returning 1 on `s` true: `out/e2_valout.log: verified`, control (the false case
  reachable) `out/e2c_valout_control.log:1` `postcondition ... may not hold`. The trusted method's ensures has
  `res == ((p_a__0 == p_out__2.v_ptr_schar) ? 1 : 0)` (`out/e2_valout.vpr:155`).
- **Stated** (S1 to S3, pred. section 3.4, unchanged): both operands are shown by the same function's contract not to be one past the
  end of their object (an unguarded `owns`/`reads` atom on `Formal i`, a string atom or a range atom with a literal count >= 1, or a
  `GlobalAddr`). Then C-equal implies the same cell, so c = m at the occurrence and any position is sound. One operand is not enough
  (the other may be the one-past-the-end address of the block before it).
- **Designation**: a strong occurrence whose one operand is an *output* (the `Result`, a field of it, or a post-state load of a cell
  the function owns: an unguarded `owns` atom of the `requires` on that place, no load step) and whose other operand is an *input*
  (no `Result`, no post-state load of an owned cell: a `Formal`, an `Old(...)`, a `GlobalAddr`, `p + i`, `&p[i]`, a `?:` of those).
  Decision 0037 item 12 already reads these as identity because "a contract states which object a pointer designates" and a
  result is only `WF` (so a row could never be proved). The author's obligation is that the function **returns or stores that very
  pointer** (not a C-equal alias of another object). This is the one place the rule leaves a gap that is not syntactic: section 3.4.

Why a designation needs exactly one output and one input: two inputs (`r == 1 || p == q`) are a comparison the function does not
construct (its truth is a fact about the caller's pointers, which the function can only observe: pc.c's shape); two outputs bridge
two designations into an equation between the inputs they designate (section 3.2, e1); "input" must be honest about state: a
post-state load through a place the function cannot write is an input (section 3.3, e3).

## 2. The rule P

Applies to a function `f` with `f.body == nullptr && !f.trusted_reason.empty() && !f.pure && !f.predicate && !f.lemma` (positive
identification: pred. section 2; the checker's own trusted-declaration condition, `check.cpp:2928`; the vlibc routines and the
platform allocation views fall under it too and need no exemption, section 4.3). Rule keyed to the **VIR** of `f.ensures_`
(each clause, root `&&` across clauses), in `Checker::function` after `atoms(f)` (`check.cpp:3005`), refusing as a `check_program`
problem at the comparison node's `loc`, which `encode.cpp:45103-45130` reports as `error #cerastes-unsupported_expression` at that
C line (exit 2). No new tag, no front-end change. [R for the layer: `check.cpp:2669`, `2928`; `encode.cpp:45100-45130`]

**Walk.** `walk(e, pol)`, `pol` in {+, -, v}; start `walk(clause, +)`; `e = bool_core(e)` first (`vir.h:1699`).
- `Binary LAnd`/`LOr`: both operands, same `pol`. `Unary Not`: operand with the flipped `pol` (v stays v).
- `Cond` of Bool arms: arms with `pol`, condition with v. `Old(x)` over a Bool/pointer expression: `x` with `pol` (pre-state facts).
- `Binary Eq`/`Ne` with pointer-typed operands (`a->type.is_ptr()`), **neither operand `Kind::Null`** (lowering's own exemption,
  `lower.cpp:7545`): an *occurrence* O. Its class: `pol == v` gives VALUE; else STRONG if `(op == Eq) == (pol == +)`, else WEAK.
  Both operand subtrees are then walked with v (a comparison nested in an operand, e.g. in a `?:` condition, is a VALUE).
- Every other node (any other operator, `Call`/`Apply` arguments, `Forall`/`ForallArg` bodies, `Field`, `Deref` operands, `ToBool` and
  `BoolToInt` that `bool_core` does not peel, `Instance`, `OldValue`, ...): all children with v. An `Apply` whose callee's `pure_body`
  (transitively, visited-set guard) holds a pointer `Eq`/`Ne` of two non-null-constant operands is itself a VALUE refusal, with no
  escape (pure bodies compare by identity with no row: pred. section 3.5, `pure_ne.c`; limit, home M8).

**Verdict per occurrence** (the first line that applies):
1. WEAK: accepted.
2. STATED (S1 to S3 hold for both operands): accepted, any class.
3. STRONG and a designation: accepted, subject to the **chain rule** below.
4. Anything else (VALUE not stated; STRONG with two inputs; STRONG with two outputs; STRONG where an operand is not a recognized
   input or output form): refused.

**Chain rule.** For each output term K (the `Result`, `Field(Result, k)`, or a post-state `Deref` of an owned place, keyed by the
place key of `atom_place`, whose key is syntactic: an unrecognized spelling is refused), any two accepted designations of K must
have a lowest common ancestor in the walk that is `LOr` or the `Cond` itself (the arms). Two designations of K joined by `&&` (or by
two `ensures` clauses) are refused: that is `r == a && r == b`, i.e. `a == b` stated through the result (section 3.2).

**Output terms and owned places.** A `Deref` (post-state, not under `Old`) is an output iff the `requires` holds an unguarded `Owns`
or `OwnsRange` atom whose place is a prefix of the load's place with no load step between (`owns(*pp)` covers `*pp`; `owns(*p)`
covers `p->q`; `owns(g)` covers `g`). A `Deref` of a place reached only through `reads`, or through nothing, is an input.

**Message** (one line, `unsupported_expression`): "a comparison of two pointers in the `ensures` of a function without a body states
which object a result or a stored pointer designates (`r == p`, `*pp == old(*pp)`), or weakens the claim (`!=`), or the contract
shows that neither pointer is one past the end of its object; this one reads the model's identity as C's equality (decision 0037
item 12, record 0075 item 18)". The three refusals (value, two inputs, chain) may carry a short tail naming which.

## 3. The escape search (pc.c's claim through each form)

Every refused form has a program that verifies on `frozen/base`. Hole = a program the tip verifies that a real C run falsifies.

### 3.1 Top-level conjunct in either polarity (candidate (a)) is unsound by itself
`p/e6_toplevel.c`: `void must_equal(char *a, char *b) ensures(a == b);` called as `must_equal(&x[1], &y[0]); return 1;` with the
caller's `ensures(r, r == 0)`: `out/e6_toplevel.log: verified`; the method's ensures is the bare `p_a__0 == p_b__1` (`out/e6_toplevel.vpr:101`).
Role decides, not position: a top-level `a == b` of two inputs is refused by P (verdict 4); a top-level `r == a` is a designation.

### 3.2 Designation: two inputs through one output is the pc claim again (candidate (c) needs the chain rule)
`p/e1_and2.c`: `char *same_ptr(char *a, char *b) ensures(r, r == a && r == b);` The honest `return a;` satisfies E_C when the
addresses coincide; the caller `same_ptr(&x[1], &y[0])` then has `a identical to b`; `f` returns 1 under `ensures(r, r == 0)` and
`out/e1_and2.log: verified` (method ensures `(res == p_a__0) && (res == p_b__1)`, `out/e1_and2.vpr:126`). Refused by the chain rule
(two designations of `r` joined by `&&`). `(P && r == a) || (Q && r == b)` and `r == (c ? a : b)` stay accepted (alternatives; `pick`
and `pick2` in the suite). The same bridge through two outputs (`r == *out && *out == a && r == b`) puts `*out` or `r` on two
designations: refused by the same rule.

### 3.3 Designation through an output that is really an input
`p/e3_readsload.c`: `requires(reads(*pp)) ensures(r, reads(*pp) && (r == 1 || *pp == q))`: the post-state `*pp` reads a cell the
function cannot write, so `*pp == q` compares two inputs; the caller with `c = &y[0]`, `q = &x[1]` verifies `r == 0` while returning
1 on `s == 0` (`out/e3_readsload.log: verified`; ensures `(res == 1) || (p_pp__0.v_ptr_schar == p_q__1)`, `out/e3_readsload.vpr:156`;
control `out/e3c_readsload_control.log:1` fails the postcondition). This is why an output `Deref` needs the unguarded `owns` atom.

### 3.4 What no syntactic rule closes: the alias obligation of a designation
`p/e4_alias.c`: `char *g(char *a, char *b) requires(owns(*a) && live(b)) ensures(r, owns(*a) && live(b) && r == a);`
Honest in C: `return a == b ? b : a;`. When `&y[0]` and `&x[1]` are the same address it returns `b = &x[1]`, a pointer to x's
one-past-end, which C also calls equal to `a`. The caller `q = g(&y[0], &x[1]); *q = 1;` verifies (`out/e4_alias.log: verified`; the
control without `r == a` is refused, `out/e4c_alias_control.log:1-3`: `lifetime`, `null-dereference`, `permission`). The model reads
`r == a` as "the result is `a` itself"; the function returned something C-equal. A designation is therefore sound **only under the
obligation H: the function returns or stores the very pointer the contract names, never a C-equal pointer of another object** (the
vlibc string routines meet it: record 0075 item 15 verifies their bodies against `__r == __dest`). H is the same kind of promise
as every other part of a trusted contract (decision 0012 item 1) and is what decision 0037 item 12 already says in "a contract
states which object a pointer designates". It cannot be stated in the contract (a result carries no atom: record 0037 item 15,
`unsupported_annotation`; the encoder already refuses `owns(*r)` beside `r == p`, `reject_bodiless_block_result_is_formal.c`).
If the owner does not accept H, the only sound rule is L and `r == a` becomes inexpressible in a bodiless contract.

### 3.5 Other escapes tried (each refused or sound)
| Attempt to say `a == b` (inputs) through | result |
|---|---|
| a weak occurrence of the same pair beside a strong one (`(a != b \|\| r == 1) && (a == b \|\| r == 0)`) | the second conjunct is STRONG with two inputs: refused (`pc_polar.c`) |
| `r == 1 \|\| a != b` and `r == 0 \|\| a == b` as two clauses (`pc_polar2.c`) | the first accepted (weak), the second refused |
| double negation `!(!(a == b))`, `!(a != b)`, `old(a == b)`, `Old` over an input pair | polarity flips and `Old` passes through: STRONG, two inputs: refused |
| a `?:` condition, an operand of `==`/`+`, a call argument | VALUE: refused unless stated |
| the pointer `?:` operand (`r == (a == b ? p : q)`) | the inner comparison is walked with v: VALUE, refused |
| a pure function (`r == eqp(a, b)`, body `a == b`, transitive) or a `forall` body | refused (no row in a pure body) |
| a field of a by-value struct (`s.q == t.q`) | inputs: refused as two inputs |
| the same output spelled two ways (`*pp`, `pp[0]`) to dodge the chain rule | the second spelling has no valid place key: refused |
| an `Apply`/`OldValue`/`Instance` operand | not a recognized input or output form: refused |

## 4. The suite's impact

Method: pred.'s scans (`il-analyst-662/scan2.txt`, `cand/hits.txt`, `vscan.py`) re-read class by class, plus my whole-suite Viper scan:
`il-analyst-662b/vscan_all.txt`, `vscan.py` over all 6240 non-c23 Viper files of `$S/base/vpr` (28 distinct tests; two are false
positives of the frame expansion, `framed_b2.c` and `struct_bodiless_frame.c`: the comparison is the lowering's frame expansion,
`p_p__0 == p_q__1` in `vscan_all.txt`, not a C comparison), and a scan of pure bodies comparing two Ref parameters (`pure_scan.py`: 3 files, all
`ptr_spec_apply_quantified_callee_row` and its twins, none reaches a bodiless `ensures`). [R] files above.

### 4.1 Under P: 2 files flip, both deliberate and both STOP
- `tests/memory/old_loop_entry_given_plain.c` (`expect: verified`, L14): `bool eq(const int *x, const int *y) ensures(r, r == (x == y));`
  called `eq(q, a + n)`: pc.c's own form (VALUE). Rejected, `unsupported_expression` at L14.
- `tests/memory/negative/old_loop_entry_given_equal.c` (`expect: error permission @ L27`, L19 is the comparison): the same `eq`.
Both flip under every rule (B, L, P): the pair's premise (`q == a + n && owns(*q)` told by a trusted callee) is the unsound derivation.
They cannot be mended by atoms (`a + n` is no cell). A sound replacement needs an out-parameter designation
(`void get(int *a, int n, int **out) requires(owns_range(a, n + 1) && owns(*out)) ensures(owns_range(a, n + 1) && owns(*out) && *out == a + n)`
and the loop owning `**out`), a new test pair: the orchestrator's decision (invariant 1: no `expect:` edit by me).

### 4.2 Accepted unchanged under P (all with designation or weak occurrences)
Verified tests: `vlibc/vlibc_alloc_pick.c` (`(c != 0 && r == a) || (c == 0 && r == b)`: two designations of `r`, LCA `||`);
`memory/` `bodiless_retarget_tied`, `bodiless_owns_two_tied` (`*pp == old(*pp) && *qq == old(*qq)`: two outputs, each once),
`owns_block_load_two_tied`, `owns_block_load_bodiless_tied`, `owns_block_load_formal_and_load`, `cell_store_then_read_and`,
`cell_store_then_read_cond`, `cell_store_then_postfix_and`, `heap_call_results_many` (`r == a`), `matrix_member_split` (`r == a`,
`r == (c != 0 ? a : b)`), `ptr_spec_result_add` (`r == p + i`), `owning_field_bodiless`, `owning_field_bodiless_chain`
(`a->b == old(a->b)` with `owns(*a)`); all their negative twins; `restrict_body_callee_arg.c` (`x != &g || *x == 2`: weak);
`restrict_body_callee_pointer.c` (`r == &g`, `r == x`, `*out == &g`, `r.q == &g`: designations); the doc example
`memory/pointer_arithmetic_contract_error.c` (`r == p + i` accepted; its own expected error is unrelated). Every `reject_*` file
whose comparison the encoder refuses first (`encode.cpp:45103`) is unchanged.
The one **precondition of this list: each `*pp == old(*pp)` needs an unguarded `owns` atom on the cell in the `requires`**; I read
all of them: `bodiless_retarget_tied.c:10`, `owns_block_load_*`, `heap_guard_*`, `owning_field_*`, `owns_block_global_bodiless_pathpartner.c`
(`owns(g)`) have it. A phase-2 regeneration over the whole suite is the exact measurement (the Viper of an accepted program must
not change at all: `scripts/vprdiff.py` against `$S/base/vpr` must show exactly the two files above).

### 4.3 vlibc and the platform
The six `string.h` contracts state `__r == __dest` / `__r == __s` once each (designation, no other equality on `__r`); `malloc`/`calloc`/
`free` compare to `NULL` only (exempt); `memcmp`/`strcmp` compare ints (`third_party/vlibc/include/vlibc/string.h:57-95`,
`stdlib.h:45,48,51`). No exemption and no `vir::Function` flag is needed under P.

### 4.4 Under L (for the owner's comparison)
About 40 files (pred. 5.1: 16 verified or example, about 25 negatives), among them every designation above (so `id`, `pick`,
`*pp == old(*pp)`, `r == p + i`, `r == &g`, and under L a `bool` flag on `vir::Function` for the vlibc routines).

## 5. The trusted `requires` mirror (not to be built unasked)

For a trusted `requires` R the caller proves R_m and the real function relies on R_C: sound iff R_m implies R_C, i.e. R is
increasing in the equality: the strong occurrences are free, and the **weak** ones (`requires(a != b)`, `requires(n == 0 || a != b)`,
`requires(!(a == b))`) and every VALUE one are the hole, dually. `p/req_ne.c` (pred.): `differ(&x[1], &y[0])` verifies; a real
`return a != b;` may return 0. A designation has no meaning in a `requires` (no output), so the whole rule reduces to: in a
bodiless function's `requires`, a pointer `==`/`!=` of two non-null operands is accepted iff STRONG, or STATED, else refused. The
same S1 to S3 forms work (the atoms are in the same `requires`). Suite: 0 tests flip (my scan of every bodiless `requires`,
`il-analyst-662b/scanreq.txt`, finds only `b == a` in `pure_keep_fact_*_alias.c`, strong, and `p == p2` in a reject test). A test
and a diagnostic would be added if the owner says yes; the code is ~30 lines on the same walk with the polarity test inverted.

## 6. The tests I propose (C pins for the test-mutator; rejection self-test cases for the builder)

Refused (each `rejected cerastes-unsupported_expression @ L<comparison>`, modes c23 and c++20): pc.c (`r == (a == b)`);
`pc_polar.c`; `pc_polar2.c` (second clause); `e6_toplevel.c`; `e1_and2.c`; `e2_valout.c`; `e3_readsload.c`; `r != (a == b)`; a `?:`
condition `((a == b) ? r == 1 : r == 0)`; one operand stated only (`requires(owns(*a))` beside `r == (a == b)`); `live` only;
`owns_block`; a guarded atom; a loaded pointer pair `r == (*pp == *qq)`; `r == eqp(a, b)` (pure, also transitive); the `Cond`-nested
comparison in an operand; `old(a == b)`; `!(!(a == b))`.
Accepted, each a must-verify with a must-fail twin that makes the claim wrong: weak (`e5_weak.c` and its twin, verified here);
`r == a`, `r == (c ? a : b)` and `*pp == old(*pp)` (the suite's existing tests: name them in the record, no new file);
`(P && r == a) || (Q && r == b)` with a caller that distinguishes; stated forms a to g of pred. section 6 (a `cerastes_string(a) &&
cerastes_string(b)` pair, literal-count range atoms, `reads` pairs, `&g` with a `reads` operand, an atom after the comparison in
clause order); a null comparison `r == (p == NULL)` (exempt) and a declaration with a body elsewhere in the unit (not trusted).
Self-test `rc` cases: the refused programs above (value, two inputs, chain, not-owned load, pure, nested) with `must_contain` a fixed
fragment; `lc`-style accepted builds for weak, stated, designation (result, owned load, cond arms) and the chain's `||` form.
`e4_alias.c` is **not** a test: it documents H (an example in the record only).

## 7. The rule as a user reads it (for `annotations.adoc`) and the record text

**User paragraph.** In the `ensures` of a function without a body, `==` and `!=` between two pointers read as "the same object and
position", not as C's comparison (two pointers into different arrays can compare equal in C when one is one past the end). A trusted
contract may therefore use them in three ways. To say what a result or a stored pointer is (`r == p`, `r == (c ? p : q)`,
`*pp == old(*pp)`): the function must return or store that very pointer, not another pointer with the same address. To weaken a
claim (`r == 1 || p != q`, `!(p == q) || r == 0`): any use of `!=` that only makes the contract easier to satisfy. Or on pointers the
contract shows are not one past the end (an `owns` or `reads` atom, a string, a range of at least one element, the address of a
global): then C's and the model's answer agree and the comparison may stand anywhere. Anything else is refused at its line: a
comparison whose answer is used as a value (`r == (p == q)`), a comparison of two arguments that the contract asserts (`p == q`, `r == 1
|| p == q`), and two `==` equalities of one result that would make two arguments equal (`r == p && r == q`). Say what you mean with
a body, or state the atoms.

**Record text** (amendment of decision 0037 item 12, with question 662; the record numbering is the orchestrator's): "Item 12,
amended (M4.6 session 8, question 662). A pointer `==`/`!=` in a contract is the model's identity (unchanged). In the `ensures` of a
function the program trusts (no body), a comparison of two pointers neither a null constant is accepted only if (i) it is weak: with
the polarity defined through `&&`, `||`, `!` and the arms of `?:`, it is `!=` positive or `==` negative (C's reading implies the
model's); or (ii) both operands are shown not one past the end of their object by atoms of the same contract (an unguarded `owns` or
`reads` atom on the parameter, a string atom, a range atom with a literal count of at least 1, a global's address); or (iii) it is a
designation: strong, one operand an output (the result, or a cell the contract owns, read after the call), the other an input, and no
two designations of one output joined by `&&`. A designation is the author's promise that the function returns or stores that very
pointer (obligation H); every other comparison is refused (`unsupported_expression`, at the comparison). Why: the model is stronger
than C at a strong occurrence and at a value; probes in the session. Not covered: a pure function's pointer comparison is refused
where a trusted `ensures` reaches it. The `requires` of a trusted function is the mirror image (not built). The tests
`old_loop_entry_given_plain.c` and `old_loop_entry_given_equal.c` used the refused form and are replaced."

## 8. Decisions needed

1. **Owner (question 662, restated):** the literal rule L (refuse unless the row condition is stated; flips about 40 tests; `r == a`,
   `*pp == old(*pp)`, `r == p + i` become inexpressible without a body) or rule P (flips 2; designations accepted under the
   obligation H of section 3.4, which no syntactic rule can discharge). Recommended: P. The question must say that P leaves H as a
   trusted obligation and that L is the only rule without it.
2. **Orchestrator:** the `old_loop_entry` pair (section 4.1): STOP; who rewrites it (a designation through an out-parameter).
3. **Owner:** extend to the trusted `requires` (section 5). Recommended: yes, it flips nothing; build it with the same walk.
4. Whether the first slice of S1 to S3 is enough (pred. 8.4); I add nothing: `n >= 1`, a loaded pointer with `owns(**pp)`, and
   `OwnsBlock` sizes stay refused (home M8).
5. The `Apply` of a pure function whose body compares pointers is refused outright here (no "stated" escape): a later refinement can
   map the callee's formals to the arguments and accept the application when the callee's own atoms exclude one past the end.
