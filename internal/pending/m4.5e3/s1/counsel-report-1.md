**Counsel, call 1, M4.5e3 session 1: six answered, none sent back. Q1, Q3, Q5, Q6 as you propose, with conditions; Q2 and Q4 with changed text.** Includes your message on Q4 and Q5. No answer accepts a soundness risk.

**Q1. Collapsed argument: (a), settled.** Fails closed.
- Why: a `requires`/`ensures` cannot bind a local, so the block-term path in `contract_read` and `forall_expr` is needed anyway. The bound-local form is a second path for code only, not a smaller one (`t-a-check.md` §5, `t-a-encode.md` §5, `t-a-lower.md` §7).
- Text for item 6: "each widened test names the admitted roots: member steps only over a bare `Formal` (contract), a local structure or a pointer variable that is not address-taken (code), or Q3's global". Never "a `MemberAddr` of array type": that also admits `p->q->a`, `r->a`, `v[1].a`. A global or member root must BE the argument, not its `forall_arg_root`, or `&g[1]` enters (check.cpp 8126).
- Two more places: `quantified_callee_offset` looks only at `ElemAddr`, so a collapsed `p->a` passes it to a callee with a quantified clause; refuse that by name until item 10 says built. `*a` in a contract needs a new refusal (check.cpp 8218 is `loop_site` only).

**Q2. Fact (c): (a), with the condition written out; settled.** Sound as below; UNSOUND if the root-path condition is lost.
- "For an empty leaf path today's test, byte for byte" must not be the whole rule. F2's `p->a` and `q->a` have an empty LEAF path. With `p = &v[0]`, `q = &v[1]`, `block_of(p) == block_of(q)` holds, and today's test (lower.cpp 40567-40573) would equate `v[0].a[s]` with `v[1].a[s]`. Item 5 excludes it; the brief and `il-analyst-l-2.md` do not repeat it.
- Text: "(c) only between two different FORMAL roots, both ROOT paths empty, equal leaf paths, one state. Both leaf paths empty: today's test (the cell field). Both non-empty: also the same structure type, the pointee's qualifiers ignored. An empty leaf path never pairs with a non-empty one. None for member roots and globals."
- Non-empty paths open nothing: one block and one absolute slot give one element slot, the same steps one receiver and one field (T-S `ts6_*`, both twins). `has_atom_field` must ask for the leaf, not the field suffix: two `int` leaves share `v_int`.
- (b) could change existing Viper (V-0): `long` and `long long` share a suffix (3815-3848).

**Q3. `gs.a`: (a), settled; inside the plan** (§2 holds it out only "unless T-A finds its single read framed in that mode"). Fails closed. Conditions for the text:
1. **Not `const`.** Since S15 a `const` structure with an integer array member is a read-only block whose single read is framed (0078 item 5), so "framed today" alone would admit `K.a`. Refuse it in the encoder by name (1961); `ro_use_ok`'s `cx.quant` stays the backstop. Pin it.
2. Contracts of ordinary functions only, as item 7 says for F3; item 6 does not say it.
3. Item 5 (d) has no case for a global root WITH a root path. Add: "only `reads(gs)` or an atom on that member, over `0 <= s < N`, N the member's declared count".
4. Item 6's "from a bare pointer parameter in a contract" gains "or a named global structure". `gv[1].a` stays out.
- Application: built only if the reader takes a constant of member steps only, offset 0, ending at the whole array, through `kept_constant`; twins `gs.a + 1`, `&gs.a[1]`, `gv[1].a` refused. `global_member_of_address_constant` (encode.cpp, just above 25680) walks such a path already. Otherwise pinned, M8.
- T-A read the framing and did not probe it. Put one single-read probe per mode in session 4's T-S.

**Q4. Literal `false`: (a), reworded once more; settled.** No wrong program behind it: this is the lint's strength, not the lowering's.
- **Your reason is right, so the consequent need not matter:** an asserted `P ==> forall D ==> false` implies `P ==> forall D ==> C` for every C, in the same state.
- **Do the three sources write that row?**
  - `frame_flag_line`: yes, same prior, binder, trigger and D (`quantify_reads` 16397-16416; both rows take `prior && guard`, 33072 and 33082).
  - The entry flag row of `old`: yes, through `eframe` (16574-16577), in the same shape.
  - **`apply_inv`: no.** Its `InvRead` has no binder (38954-38967), so `framing_condition` (7577) writes a plain `assert P ==> false`, or `assert false` without a prior. Your wording would refuse correct text. Admit it as a second form; it is stronger, as it has no D.
- **"Before it in the same method" is not enough.** An invariant is checked in two states, so BOTH rows are needed: the entry `assert` and the one at the end of the body, of THIS loop (`loop_clause_scopes` finds both runs). The lowering writes every framing at both (33307; 33613 or 33654). In the corpus's own programs `i == 0` empties D at entry, so the entry row passes and only the back edge fails (`fql_unframed_read.vpr` 43, 54 and its header).
- **Rule:** in an `invariant` line, a literal `false` at any `&&` depth of a user quantifier's antecedent is admitted only if both runs of its loop hold (i) the same prior, binders and trigger, the same conjuncts without that `false`, consequent `false`; or (ii) `P ==> false` with the same prior. Refused anywhere else.
- **A `false` the program writes:** yes, by reading. `binary()` puts the left operand into the right one's guard (`gb = and_(guard, a.e)`), so C++ `false && a[i]` or `(i < n && false) && a[i]` gives a literal conjunct unless the front end folds it (not confirmed). C23 prints a conversion around it, which the rule does not see. The user is unaffected: the lint runs in `check.sh` (199, 229), not in the tool. Say so in the record; no exception.
- **Correct text that a later test will meet** (admit by name then): an unheld `bool` read lowers to `false` (`inv_dummy`, 6916), so `p[i].used && p[i].v >= 0` over an unheld root gives the second read a `false` guard, in the framing `assert` too (session 3).
- **The outer prior has the same hole:** `((0 <= v_i__2) && false) ==> (forall ...)` is admitted for `assert` and `invariant` (I called `contract_line_verdict`). Neither corpus has one: refuse it, with a mutant. One correct source exists: an earlier invariant line that is itself `false`; admit that by name if a test needs it.
- **Correction to the brief:** three files, not two; the self-test's `fql_unframed_read.vpr` 47 is the third, and it fits. T-L's row is met for this mutant once the battery shows 76 of 76 refused. Not seen, for the record: `(0 == 1)` and other spellings, a consequent `true`. List only does not meet the table.

**Q5. Binder-free reads: (a) still holds in Commit 1, over the RECEIVER, in antecedent and consequent alike; settled.** No soundness content (a red check at worst; Viper itself asks permission for each read).
- An open antecedent does not matter: the rule does not name conjuncts. Every heap read in any expression is still `<receiver>.<field>`, and the receivers are few. The rule for terms that name a binder (R2) also covers both sides.
- Admit, none naming a binder: `X`; `loc(block_of(X), offset_of(X) + E)`; and as a call's actual `loc(GB_g(), 0)`, `loc(member(..), k)`, `loc(block_of(Y), offset_of(Y) + K)`. E follows the same rule for its own reads. Each needs a positive fixture and its lower.cpp line, since most are in no corpus file.
- Refuse until a program shows them: R7, R8 and a field read as an actual (`t-a-lower-shapes.md`, "Not confirmed").
- **Correction:** that file and the lint-owner's forms scanned `base/vpr` only. The self-test has `X.v_int` (`fq_cell_read.vpr` 56) and `offset_of(X) + <constant>` (`e2c4b_clause_unindexed_bare_ok.vpr` 41); a one-shape rule turns its lint red.
- For "cannot check": that X is the right root. Item 11 (2)'s "from the baseline corpus" becomes "from the corpora and T-A's list of shapes".

**Q6. Read-only count: your sentence, settled for item 8; the flip (1971) is the owner's.** Fails closed; no reason against it.
- Word it by the object: "a read of a NAMED read-only object (a `const` object of static storage, or its member) is not such a read". "A read of a read-only block" would also cover `*n`, where `n` may point to one. A named constant folded to its value is no read and stays accepted.
- Put 1971 in handoff §8 with its session; the answer is due before session 5's code.

**Beside the questions (should fix before Commit R)**
- **Another T-L row without a disposition:** a body read whose FIELD is swapped lints clean in 8 of 8 `invariant` and 15 of 17 `assert` mutants (`battery-base.md` 34-36). R3 sees it only where a term has two reads, and item 11's "cannot check" list does not name it. By the table's letter it blocks as `D && false` does. Tie the field to the root's atom now, or record it as open until session 2's leaf table. The shifted tie and the `f__wf` state swap are on that list already.
- Every "whole corpus" claim for the hardened lint must name both corpora, `base/vpr` and `base/st`. I ran `closure.py` and `names.py` on `base/st`: nothing new but fact (a) of a pointer element, already known.

**Checked:** the plan's §2, §3 and tables; the draft record; T-A, T-L, T-F, T-S and the shapes file; the code and Viper lines cited; my read-only scans of both corpora with the lint's parsers. **Unverified:** T-S's verdicts, the battery's counts, the encoder probes; the `apply_inv` and entry-`old` rows are from the code, no corpus file prints them. No build, test or verifier run.
**Needs:** the battery and both corpora on the hardened lint (lint-owner, before the snapshot); whether the front end folds `false && a[i]` (one front-end probe; it changes only the record's sentence).
