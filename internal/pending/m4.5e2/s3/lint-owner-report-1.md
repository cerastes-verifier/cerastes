# lint-owner report 1 (M4.5e2 session 3, instance 1: Step 0's reference, question 505's table, the plan of Part C's rules)

"read" = I opened the text; "ran" = executed. **No file of mine is changed**: `scripts/lint_viper.py` md5
`aa1469078ea236105ae3cf3144f5f195` (ran `md5sum` in the worktree; same as session 2 left), `lint_mutate.py`
`fdd8c308784ca1e85901a1c4c1aecb53`, `lintcmp.py` `c22b3ce832915d38ebe7fa7a106659b6`, `test_lint_viper.py`
`1430b98753b99911590824370adc2507` (it holds PartXRowTests, committed in session 2). `git status --short` is empty.

## 1. Task 1: the reference (Step 0)

**Reference at aeffe16c (ran, lane `lint`, 6 jobs; `git status --short` in the lane empty before and after; lane `lint_viper.py` md5 `aa1469078ea236105ae3cf3144f5f195`, the same as the worktree's and as session 2 left it).**
- Baseline: edg-backend's "BASELINE READY" (run `20261203T205222Z-15de031b`): regeneration 7,832 `.vpr` + `.map` with MANIFEST, VIR self-test output 3,738 `.vpr` + `.map`
  (vir.log: "3738 lowering cases written, 641 rejection cases checked, 0 problems"). Copied inside the box (`cp -a`) from lane `base`'s `build/e2s3-base/{regen,vir}` to
  lane `lint`'s `build/e2s3-lint/base/{regen,vir}` (344 MB).
- `python3 scripts/lintcmp.py --base . --jobs 6 --out build/e2s3-lint/ref build/e2s3-lint/base/regen build/e2s3-lint/base/vir` (real 2m20s):
  regen **7,832 files, 0 problem lines**; vir **3,738 files, 0 problem lines**; **TOTAL 11,570 files, 0 problem lines, 0 newly refused, 0 gone.** Files in the lane:
  `build/e2s3-lint/ref.{0,1}.{base,new,NEW,GONE}` (all empty; 0 = regen, 1 = vir). Worktree copy of the console output: `build/m4.5e2/tmp/ref-run.txt`.
- `python3 scripts/lint_viper.py build/e2s3-lint/base/regen` (the plain lint, MANIFEST read; real 10m35s; the box's load average, read from `uptime` beside the runs, was 780 to 870
  (the cause is not checked: the capped table was in force until 21:00 and I do not know what else ran; flagged to the orchestrator); session 2 took 5m18s for 7,808 files): **"lint_viper: 7832 files clean (run 20261203T205222Z-15de031b)"**, output in lane `build/e2s3-lint/plain-regen.txt`.
  The plain lint over the vir directory is not run (no MANIFEST; lintcmp judged the same 3,738 files).
- Against session 2's first reference (11,533 files: 7,808 + 3,725): 11,570 now (7,832 + 3,738), +24 regeneration files and +13 VIR cases. Session 2's own x25 numbers
  (7,808 regeneration, 3,738 VIR) show the VIR count was reached in session 2 (Part X's 13 e2x_* cases); the cause of the +24 regeneration files is not established (I did not diff the two file lists).
- Frozen base lint for this session's `lintcmp --base` and `lint_mutate --base`: lane `build/e2s3-lint/lint-base-aeffe16c/{scripts,internal/decisions}` (`git archive` of aeffe16c;
  md5 of its `lint_viper.py` as above). Not run: the lint's self-tests (nothing changed; the briefing asks for no run of them), `lint_mutate.py`.
- The other tools' md5: `lint_mutate.py` `fdd8c308784ca1e85901a1c4c1aecb53`, `lintcmp.py` `c22b3ce832915d38ebe7fa7a106659b6`, `test_lint_viper.py` `1430b98753b99911590824370adc2507`.


## 2. Task 2: condition (2) of question 505 (no edit of `scripts/lint_viper.py`)

Method. **Ran** an unfiltered census (a Python script over the whole file, 12,137 lines, build/m4.5e2/tmp/eq0.txt for the `== 0` sweep): every
line that holds `offset_of` and is not a comment, grouped by its enclosing `def`: **37 scopes** (36 functions and the module's constant block, 11 lines at 94 to
188: regexes and tables for the `program_start` and view texts, read only as names). A second sweep over every spelling of
`offset_of(..) == 0` (with `==0`, regex-escaped `\(offset_of\(..\)\)==0`) found 15 lines in 7 functions (2.2). **Read** (opened the text around the hit):
`range_atom_row_problem`, `index_row_problem`, `_own_first_slot_range`, `method_atoms`, `wf_fact_verdict` (8815 to 8835 and 8876 to 8925), the marked-row branch of
`lint_quantified_rows` (9940 to 10040), `_pf_atom`, `pf_requires_problems` (10410 to 10490), `_reads_as_markers`, `_callee_quantifier`, `hva_fact_problem`
(10750 to 10830), `has_offset_zero`, `carried_term_family`' preface, `owner_assignment_ok`' hits and `_site_amount_inner`/`_agg_slot_base`' hits. **Not read**
(only the hit line and its neighbours; each is a view, a global-facts or a copy-source text with no range bound of a contract): `leaf_value`,
`_range_amount_inner`, `_first_slot_leaf`, `_std_type_range`, `method_len_facts`, `lint_copy_source_rows`, `wf_guarded_rows`, `block_clause_problem`,
`struct_wf_*`, `_is_struct_*`, `_allocation_variants`, `_receiver_of_line`, `view_problem` (beyond 4273), `lint_owning_global_tags` (beyond 4033 to 4059),
`lint_carrier_clauses`, `_plain_condition_problem`. Line numbers are this tree's (md5 above). The census credits a module-level line (a comment or a constant between two `def`s: 3501, 4585, 7862) to the preceding `def`, so `lint_carrier_clauses` (3501), `has_offset_zero` (4585) and `method_len_facts` (7862) are the nearest def, not the owner of the text.

### 2.1 The range-bounds sites (report 5's ten, and what the census adds)

Report 5's ten (its section 5, mapped line by line to a row: 7758 and 7761 = row 1; 6178 = 2; 8233 = 3; 8695 = 4; 8825 = 5; 8901 = 6; 10027 = 7;
10196 = 8; 10424, 10445, 10449 = 9; 10478 = 10; its 2755, 2782, 3555 are 2.2's owner or slot rules). **The census adds three range-bounds sites that report 5 did not
list (rows 11 to 13)**, none of which changes the verdict below.

"When the anchor admits an offset" is the column the advisor asked for: today row 1 refuses first and masks every reader after it; the column says
what each reader does once row 1 passes an offset text (read, not run: there is no offset text to run on).

| # | function, line | what it pins | kind | what the reader does on an offset text once row 1 admits it | the second production would read |
|---|---|---|---|---|---|
| 1 | `range_atom_row_problem`, 7758, 7761 | the bounds of the quantified `requires`, `ensures` and pure-`assert` rows of a range atom: lo `offset_of(X)`, hi `offset_of(X) + <count not naming k>` | **range-bounds** (the anchor; 270 lines refused on S52 (a)/(b)) | refuses (that is the anchor) | lo = `offset_of(X)+K`, hi = `(offset_of(X)+K)+N`; new `elif` before `elif low != ...`; the `else:` zero branch not edited |
| 2 | `index_row_problem`, 6178 (and 6159, 6180) | the first range of a row with a second binder (a leaf of an array of structures, an array of arrays) in pointer form | **range-bounds** | refuses (`lo0 != offset_of(x)`) | the same helper, only if a `struct S *` base at an offset reaches it (item 9: "a range over one structure"): decided on the first probe |
| 3 | `_own_first_slot_range`, 8233 | a heap array part's first slot: `offset_of(X) <= k < offset_of(X) + <digits>`, X the part's bound local | **heap-block start rule** (it states that the range starts at the block's own first slot, which is what ties the snapshot amounts to it) | refuses an offset (returns None); S52 (c) draws 64 lines here | nothing: Part D's and Part H's, stays |
| 4 | `method_atoms`, 8695, 8698 | collects `RangeAtom`s (formal, field, amount, count, guard) from `requires`/`ensures` rows whose lo is exactly `offset_of(X)`; consumers: 8808, 8822, 8880, 8904 (fact (d)), 8920, 9354 (site counts), 10770 (keep fact) | **range-bounds** (an atom reader) | **Corrected after the advisor's read of 8686/8687:** `method_atoms` first appends a `kind == "read"` atom (formal X, field `v_<t>`) for EVERY `loc(block_of(X), ..).v_<t>` in a clause, before it tests the bounds, so an offset `acc` row or type-range row DOES give X a `read` atom with its field, and only the `kind == "range"` atom is missed. So: 8822 (`atoms_of(p)` non-empty), 8880 (one field) and 8920 (`fields_of` single and equal) are **passed**, not refused: **`__wf` facts (a) the type range, (b) the scalar tie and (c) two parameters on one block are read as at offset zero once row 1 admits the row (S52 (e)'s `__wf` rows lint clean for that reason)**; they never read the offset or the count. The consumers that filter `kind == "range"` refuse (fail closed): 8904/8905 (fact (d): `reads` empty, falls to its refusal text), 9354 (site counts lack the pointer, so `app_guard_quantifier_problem` refuses the marker read), 10770 (the keep fact). 8808 reads cell atoms only (unaffected). Read, not run | collect offset atoms in a separate list only when a rule needs one (P3); never add them to `ctx.atoms` as `range` atoms without teaching the partner tests (8908, 10774) the offset (a K-blind compare would pair atoms at different K) |
| 5 | `wf_fact_verdict` fact (b), 8825 to 8828 | the scalar tie `hvq_p_st(offset_of(p) + e) == hv_...` of a cell atom's ghost | **cell index**, not a range | already admits `offset_of(p)+e` for a heap-free `e` over the method's formals | nothing |
| 6 | `wf_fact_verdict` fact (d), 8896 to 8913 | `forall s :: offset_of(p) <= s && s < offset_of(p) + n ==> post(s) == pre(s)` tied to a `reads_range` atom pair | **range-bounds** | as row 4: no offset atom, so `reads` is empty and it refuses (fail closed) | only if a probe reaches `reads_range(p + k, n)` beside a quantified `ensures`: needs row 4's offset atoms with K compared |
| 7 | `lint_quantified_rows`, 10027 (`wea_tie_problem`) | the ending row under a flag snapshot `wea_<..>`: count `offset_of(X)+<digits>` | **heap-block start rule** | n/a (heap parts only) | nothing: Part D's |
| 8 | `_pf_atom`, 10196, 10198 | the range atom of a `pf_` function's own `requires`: lo `offset_of(p)` of ITS OWN formal | **range-bounds of a `pure` definition** | n/a: a definition's atom is over its own formal | nothing: the offset of `pure(p + 1, n)` is in the ARGUMENT; a `pure` body with pointer arithmetic stays rejected (M4.5f1) |
| 9 | `pf_requires_problems`, 10424, 10445, 10449 | the same atom's `acc(.., wildcard)` line, its element-range line, the bound `offset_of(p)+n <= len(block_of(p))` | **range-bounds of a `pure` definition** | n/a, as 8 | nothing |
| 10 | `pf_requires_problems`, 10478 | a `pure` cell atom's bound line `offset_of(pn) < len(block_of(pn))` | **cell bound** | n/a | nothing |
| 11 | `_reads_as_markers`, 9229, 9230 (used by `app_guard_quantifier_problem`) | the INRANGE membership of an element read in a quantified application's guard: `block_of(loc(block_of(X), q)) == block_of(Y) && offset_of(Y) <= offset_of(loc(..)) && offset_of(loc(..)) < offset_of(Y) + n ? loc(block_of(X), q).v_t : 0` | **range-bounds** (a read's membership) | no match for an offset interval (the regex is `offset_of(Y)<=` and `offset_of(Y)+n`): the read is left as text, the marker comparison then differs from the expected quantifier and the line is refused (fail closed) | `pure(p + 1, n - 1)` with a quantifier (record item 10's application bases): the second production would be this regex at `(offset_of(Y)+K)`; **not planned unless a probe reaches it** |
| 12 | `_callee_quantifier`, 10682, 10683 | the same regex, for the callee's quantified `requires` at an application | **range-bounds** | as row 11 | as row 11 |
| 13 | `hva_fact_problem`, 10784 to 10786, 10792 (the keep fact) | the callee's atom intervals at the arguments inside the method's atom: `offset_of(p) <= offset_of(arg)`, `offset_of(arg) + count <= offset_of(p) + n` | **range-bounds** | requires `arg` to be an identifier (`re.fullmatch(IDENT, arg)`), so a derived base `loc(block_of(a), offset_of(a)+1)` makes `ok = False` and the fact is refused (fail closed) | as row 6 |

Also read and **not** range bounds: `method_len_facts`' `ELEMENT_SLOT_RHS_RE` (7862: `loc(block_of(Y), offset_of(Y) + e)`, an element slot `s := ...` that a copy of an
ELEMENT reads, `e` digits or an identifier) and `lint_copy_source_rows` 8038 to 8060 (pointer-form rows `offset_of(t) <= k < offset_of(t)+n` are skipped by it:
"the older rules'"). Neither would read a Part C range row.

### 2.2 The offset-zero rules (every spelling of `offset_of(..) == 0`; each stays untouched)

15 lines in 7 functions, from the sweep:

| function | lines | what it says | on the second production's path? |
|---|---|---|---|
| `lint_carrier_clauses` | 3501 (a comment) | `held_<o> || (((x != null) && (offset_of(x) == 0)) && perm(tok(x)) == write)` | no |
| `owner_assignment_ok` | 3554 (comment), 3555, 3557, 3559 | `holds_token(x)` = `x != null && offset_of(x) == 0 && perm(tok) > none` / `== write`: a pointer into the middle of a block holds no token | no: owner assignments |
| `lint_owning_global_tags` | 4033, 4044, 4059 | the exemption term's `offset_of(p) == 0` conjunct (the message names it) | no |
| `view_problem` | 4273 | the heap view's prefix `p != null, WF, offset_of(root) == 0, acc(tok)` | no: heap views (Part H) |
| `has_offset_zero` | 4578, 4580, 4585 (comment) | an exemption names a block's token only through a pointer to the start of the block | no |
| `forperm_exemption_problem` | 4627 (comment), 4640 | the loop-carry exemption's `offset_of(P) == 0` message; `carried_term_family` (4595) is the family list | no, and Part C's rules do not touch the loop-carry exemption |
| `block_clause_problem` | 7493 (a docstring) | `P != null && <WF> && offset_of(P) == 0 && acc(loc(block_of(P), -1).tok) && ...` a heap block's clause | no |

The other 29 scopes that mention `offset_of` do so without an equality with 0: the guards `offset_of(v) < len(block_of(v))`, the `loc(block_of(B), offset_of(B))` slot,
the ranges (2.1) and the views (`view_problem`, 4416, 4472, 4498).

**Result: none of the range-bounds sites (2.1) is an offset-zero owner rule, none of 2.2's functions lies on the path of the second production (a new `elif`
in `range_atom_row_problem`, a helper beside it, nothing in any function of 2.2 and nothing in rows 3, 7 to 10), so condition (3) of question 505 is not
triggered.** Condition (1) is met by the design (zero branch not edited) and proved by `lintcmp` plus a diff of the function at the time of the edit; condition (2) is this section.

## 3. Task 3: the plan for Part C's lint

Evidence limit, said first: **no C-level Part C text exists yet.** The shapes below are read from the S52 fixtures (models, not emitted text) and from
report 5's measurements; the rule texts, the exact spellings (`(offset_of(p)+k)+n`, `- c`, `0 <= k`) and the real files for the twins come with the
il-analyst's lowering snapshots and edg-backend's end-to-end probes. Per the briefing no rule is written from a fixture. Each item says what it would read,
the classes of mutant that prove it, and its size (lines of `lint_viper.py`, then of tests and of `lint_mutate.py`).

### 3.1 The rules, in the order I would build them

Fail closed / unsound is the position's, as in report 5 section 3: a WEAKER trusted `requires` (a dropped bound, shape line or tie) is unsound if the lowering
regresses (the callee is assumed correct on inputs it never promised to take); a stronger one is fail closed. A stronger trusted `ensures` (a count that grants more than the `requires` took, a tie set to `true`) is unsound; a weaker one is fail closed (as report 5 section 3).

| id | rule (new text only; the zero form untouched) | reads | mutation classes that must be refused | size |
|---|---|---|---|---|
| **P1** | **The second production in `range_atom_row_problem`** (site 1). lo = `offset_of(X)+K`, hi = `(offset_of(X)+K)+N`; K non-empty, not the literal `0`, heap-free (`_heap_free`) and a plain arithmetic text (identifiers, digits, `+ - * ( )`), not naming the binder `k`. **The K rule is per clause kind, to confirm on real text**: in a `requires`/`ensures` row K is a formal or a literal (the record: "parameters and constants"); in a call row's or a return's pure `assert` (report 5 section 2 rows 3 and 5) K may be a call-row local such as `t__8` or a bound `Ref` local's offset, so one regex for all kinds would refuse real call rows. No signature change is needed (K is judged by text, not against the method's Int formals; naming which identifiers are formals would need `perm_formals`' sibling and is not asked for); N as the zero form's rem. A new `elif` before `elif low != ...`; the `else:` zero branch and the `info`/bound-local branch are not edited. Applies to every kind the function judges (`requires`, `ensures`, pure `assert`), so acc rows, the flag, the type range, the flag implications and the `old(flag) ==> flag` row all get the pin | one quantified row | **offset-dropped-from-hi** (`(offset_of(X)+K)+N` -> `offset_of(X)+N`); **offset-dropped-from-lo**; **offsets-differing** (hi names K2 or `+ 1` more than lo); hi count dropped (`rem` empty); K naming `k`; K = literal 0 (not emitted) | 35 + helper 25 = **about 60** |
| **P1b** | the same helper in `index_row_problem` (site 2), **only if** the probe shows a `struct S *` base at an offset (record item 9) | rows with a second binder | same three classes | **about 20**, conditional |
| **P2** | **The shape group** (new scope, needed so that `0 <= K` means something): for every offset-K row group of a method clause (`requires`, `ensures`) the same clause holds the lines `0 <= K`, `0 <= N` and `(offset_of(X)+K)+N <= len(block_of(X))` (same K, N text, same clause kind, any order before the group) | plain lines of an `f_` method | **shape-line-dropped** (each of the three, `requires` and `ensures` copies); **bound-offset-dropped** (`offset_of(X)+N <= len`); **bound-`<`-for-`<=`**; **K swapped for another formal** in one line; line replaced by a comment (map entries dropped) | **about 60** (a per-method group table beside `method_atoms`, no `ctx.atoms` change) |
| **P3** | **Partner equality** (`record 0065 item 8`: "Silicon is no backstop"): in one method, for one X and field, the offset-K group of the `requires` and the group of the `ensures` have the same K, N, amount and guard; an `ensures` group with NO `requires` partner: **question Q1 below** (the lowering rejects a partnerless `ensures` range today and the plan sends it to M8; whether the lint also refuses it is the orchestrator's), a `requires` group with no `ensures` partner is admitted (the callee consumed it) | the groups of P2, by clause | **partner-offset-mismatch** (the `ensures` K changed, or dropped: S52 (a) "partner matched"); **count-changed** (`n` -> `n+n`) at the `ensures` group; **amount-changed** | **about 45** |
| **P4** | **The read class's offset `c`** in a user quantifier of a contract (site `quantifier_problem`, `carries_type_range`): the antecedent's two range conjuncts, the body's reads and the trigger root agree: every occurrence of the binder's expression is `(q0 - offset_of(X))` or `(q0 - offset_of(X) - c)` with X the trigger root of that binder and ONE c per class (heap-free, literal or formal, not `0`), the type-range pair names the same expression. Zero text (`(q0 - offset_of(X))`) is read as c = 0 and unchanged | quantifier rows of `requires`, `ensures`, call-row `assert`s | **class-offset-changed** (one occurrence `- c` -> `- (c+1)`; refused today only when it breaks the type-range match); **class-offset-dropped** (`- c` removed from the body only); **root-swapped** | **about 55** |
| **P5** | **The two-class tie** (`q1 == offset_of(P1) + c1 + (q0 - offset_of(P0) - c0)`): a quantifier with two binders and the multi-trigger over two roots has this conjunct in its antecedent, with P1, P0 the trigger roots and c1, c0 the classes' own offsets (P4's). **Offset text only (Q2)**: the rule applies where a class has an offset (`- c` or `+ c1` present). Today's zero text (real `forall_copy_loop`: `q1 == (offset_of(src) + (q0 - offset_of(dst)))`, tie -> `true` clean, report 5 section 3) stays as it is and is S9's; `lintcmp` would show the zero-text variant newly refusing real files, so it is not built here | two-binder quantifier rows (requires, ensures, call rows) | **tie-dropped** (-> `true`); **tie-offset-dropped** (`+ c1` removed: S52 (e)'s drop2 mutant, the unsound one); **tie-offset-changed**; **tie-root-swapped** (the base `offset_of(src)` -> `offset_of(dst)`) | **about 70** |
| **P6** | **`f__wf` rows over a class at an offset** (row 12 of report 5's table, section 2): `(q0 - offset_of(p) - c)` with its bound `0 <= (q0 - offset_of(p) - c) && (q0 - offset_of(p) - c) < (n - c)` tied to P2's group count; reads P4's helper | `__wf` `requires` facts | **n-c -> n**, **c changed**, offset dropped | **about 40**; the rule that most needs a real `__wf` text first |
| P7 | an offset-aware `RangeAtom` (site 4) and fact (d) at an offset (site 6), the keep fact with an offset base, a `pure` application at an offset base (`app_guard_quantifier_problem`, `pf_requires_problems`' callers) | | | **not planned** unless a probe reaches the shape: today each is refused (fail closed) because no offset atom is collected |

Total: P1 + P2 + P3 + P4 + P5 + P6 = **about 330 lines of rule** (+20 if P1b), then **about 200 lines** of twins in `test_lint_viper.py` (each rule: one
refusing twin on real text, one control that stays clean, the lintcmp numbers recorded in the test's docstring as the other tests do) and **about 90 lines**
in `lint_mutate.py` for the new classes (offset-dropped-hi, offsets-differing, shape-line-dropped, partner-offset-mismatch, count-changed-at-ensures,
tie-offset-dropped, class-offset-changed; each ~12 lines, applied only to rows whose text names an offset). **Whole: about 620 lines**, inside report 5's 450 to
700 and above the plan's "300 to 500" because of P5 and P6, each of which is the first reader of its text. **Order and cut points** (my recommendation): P1,
then P3 and P5 (the two unsound classes S52 (a) and (e) showed Silicon does not catch) plus P2, then P4 and P6; P4/P6 can go to S9 as listed admissions
without making a wrong program verify through a lowering that is correct (they pin a lowering regression). That is the orchestrator's choice; the split
between "unsound if the lowering regresses" (P1 in a trusted `requires`, P2's `requires` copies, P3, P5) and "fail closed" (the rest) is the basis.

**Added after a second reading: P6's premise.** Facts (a), (b) and (c) of an `f__wf` method are passed at an offset today (row 4 of 2.1), so P6 is not a rule
that makes a refused text clean; it is a NEW reader of text that is already clean, and its need is measured on the first real `__wf` text of an offset class
(S52 (e) is a fixture, not emitted text). Until then it is listed, not planned.

### 3.1b Questions for the orchestrator (each fail closed or unsound said first)

- **Q1 (P3; fail closed, unsound only if the lowering regresses).** Whether the lint refuses an `ensures` offset range that has no `requires`
  partner. Record 0065 item 1 and plan.md send a partnerless `ensures` range to M8 as a REJECTION by the lowering; the lint would only repeat it. I would
  NOT add it (a rule the record does not state: partner EQUALITY of K and N where both exist is item 8's own text; "no partner" is not), and would list it as an admission.
- **Q2 (P5, P2 and P3's count: scope; unsound if the lowering regresses).** plan.md's S9 row already lists, as things the lint does not refuse today and S9 owns:
  a dropped shape or bound line, a trusted `ensures` whose count grants more than its `requires` took, and the tie between a quantifier's two read classes set to
  `true` (the zero-form halves of P2, P3's count and P5), "none emitted by the lowering; each a backstop the lint does not give". So Part C's rules read **only text that
  names an offset** (`offset_of(X)+K`, `- c`, `+ c1`); the zero text is not touched and S9 keeps its tightening. P5's offset-only form cannot newly refuse a real file.
  I read this as settled by the plan and ask only to be told if you read it otherwise.
- **Q3 (size: P2, P4, P6).** Whether Part C builds P1 + P3 + P5 (about 180 lines of rule: the two classes S52 showed Silicon does not catch) and lists P2, P4, P6 for S9,
  or builds all. My recommendation is the first, with P2's `requires` copy pulled forward (a dropped `0 <= K` in a trusted `requires` is unsound if the lowering regresses); P4
  and P6 pin a lowering regression only, and P6 awaits a real `__wf` text.

Existing pins the rules would flip (ran `grep -n test_listed_admission scripts/test_lint_viper.py`: 6 pins at 18875, 18887, 19016, 19027, 19047, 19057, read by
title): the one-object row missing, a row missing altogether, a changed length count in a unit with no array member, a plain row missing, a quantified row over
a different local, a dropped or re-assigned binding. **None is about a bound, a shape line, a partner or a tie, so none flips**: P2, P3 and P5 add refusals on new
text only (offset text only, as Q2 reads it); I did not open the six tests' bodies.

### 3.2 The three proofs, per rule (plan section 3 item 5)

1. **Twin on real text**: only on text a lowering snapshot emitted for a C test of Part C (`tests/memory/range_offset_*` and the probes), copied into
   `scripts/testdata/part_c/` with its `.map` as `part_x/` is; never on a fixture (the fixtures lack maps and a `// cerastes:trusted-contract` tag, report 5 section 7.5).
2. **`lintcmp --base build/e2s3-lint/lint-base-aeffe16c --new .`** over the regeneration and the self-test output: the zero form's branch is diffed byte for byte
   against the frozen base (`git diff -U0` of the function, only added lines); 0 problem lines newly refused; the `gone` lines (newly clean) are
   exactly the Part C offset rows (listed), and none is an amount, guard, kept-flag or offset-zero site (the tool classifies them).
3. **`lint_mutate.py`** over the regeneration's real files that hold the shape (all will be new files: Part C's own tests), `--expect-refused` the classes
   above for the rule under test, and the no-regression run against the base lint over the older files (the existing classes still refuse what they refused).
   A new class is run only on rows that name an offset, so the existing corpus yields no mutant of it (so the old files cannot show the new rule: the proof
   is the new files; I say so rather than claim a corpus-wide result).

### 3.3 What stays unread, pinned as `test_listed_admission_*` for S9 (each measured on real text first)
Basis: report 5 sections 2 and 3, and record 0064 item 17: **read** "What it does not do" and "Not tied to any count" (lines 1798 to 1830; questions 438 to 442) and the first
screen of "The lint step as built" (1604 to 1650: the table keyed by structure type and its tightenings); the rest of that item is not re-read. The rows a body writes over a bound
local in the pointer form (`offset_of(t) <= k && k < offset_of(t) + N`) and the marked `acc` rows are tied to no count by any rule (question 438, S9 by default): that is the
call-row and loop-conjunct admission below, inherited at an offset.

These are the admissions report 5 section 2 found for the zero form, which the offset form inherits; none loosens a rule, each is a place where the lint does
not look, and each test says so:
- the marked `assert` rows' bounds (callee entry, call rows, return rows, scope exit: `_row_acc` and `bound_row_guard_problem` read the field, the amount and
  the guard, never lo or hi): lo -> 0, hi -> `+1` clean;
- the loop conjuncts' bounds (`_loop_conjunct`), including the range place of a loop over `owns_range(p + k, n)`;
- the call-row shape assert (the big conjunction `(t != null && WF) && 0 <= t_k && 0 <= t_n && ((offset_of(t)+t_k)+t_n) <= len(...)`), its dropped parts;
- the call temporary's binding `t__<n> := loc(block_of(a), offset_of(a)+K)` and its bound row (the same admission as Part X's `b__<n>`, report 3 of session 2's
  test, to be extended to `t__<n>`);
- the guard of a value read in a contract (`INRANGE` in `res == (INRANGE ? loc(block_of(p), offset_of(p)+(k+i)).v_int : 0)`): its bounds and the cell's `+ (k+i)`;
- unlabeled `old(` inside quantified invariants and the OLDFRAME rows (Part D's);
- the offset forms of fact (d), the keep fact and a `pure` application at an offset base, if no probe reaches them (they are refused today, fail closed: say
  "refused" in the test, not "admitted");
- and everything of the zero form that report 5 section 3 measured clean on real text (a trusted `ensures` count `n -> n+n`, a dropped shape line, the tie at
  offset zero): P2 to P5 read offset text only (Q2) and do not tighten the zero form.

### 3.4 What I need to start (a list for the orchestrator to name)

1. The first lowering snapshot whose self-test output holds an offset range (C1 to C3), and edg-backend's probe `.vpr` + `.map` of: `requires`/`ensures` over
   `p + k` (one pair), a call with a derived base, a loop over the range, `owns(p[i])`, `forall(f, p + 1, n - 1)` and the two-root form
   `forall(f, p, p + 1, n - 1)` with its `__wf` method, and a `struct S *` at an offset (for P1b).
2. An answer whether the shape lines `0 <= K` and `0 <= N` are emitted as in the fixtures for a literal K or count (report 5 section 7.2).
3. An answer whether the offset is written only when it is not zero (`- c` absent at c = 0): the zero-form rules must see today's text byte for byte.

