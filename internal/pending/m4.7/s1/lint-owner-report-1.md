# lint-owner report 1 (M4.7 session 1): method stems, field prefixes, enumerations, categories, predicate rules

## Outcome

Read only; no file of the tree changed; no verifier or lint run. `L:n` = `scripts/lint_viper.py` line n (tree = 6e27aaf7).
[R] = read this session; [I] = inferred. No emitted Viper of the new shapes exists yet, so every "Part A needs" is
against the plan's / record draft's text [I].

**Decisions needed (before record 0076 is filed or before Part A's code)**

1. **The category override of item 5 breaks the lint's category pins.** [R] About 20 rules require a row's category to
   be `permission`, `leak`, `fold`, `termination`, ... (L:6876, 6900, 6909, 6935, 6976, 7428, 7961, 17974, 19113,
   21771, 21777, 21783, 21788, 21806, ...), and L:17976 requires an exact message and NO note. A dispatcher branch
   holds call-site rows (lends, marked range rows, held/framing rows), and item 5 gives them all `function-type`, a
   wrapped message and two notes. As written, lint refuses such dispatchers.
   **Proposal:** fix the wrapped message's grammar in record 0076, e.g. `... `f` does not satisfy `T`: [<category>]
   <the row's own message>`. The lint then does ONE normalisation, only for lines inside a branch of a `fnptr_call_<k>`
   body (category := the bracketed one, message := the rest; `function-type` anywhere else is refused, a non-internal
   non-function-type entry inside a branch is refused). All existing pins stay as they are. Without the embedded
   category the pins become wildcards inside the dispatcher (weaker; I would not).
   Also: the map line has at most ONE note field (7 or 8 fields: L:663, report.cpp:95-110) [R]; item 5 asks for notes
   "at the type and at the function". One of them must go, or the map format changes (driver, posmap, lint).
2. **Item 8 "its method carries the atoms `fnptr_call_<k>` carries" (a declared-only function that takes K).** [R] A
   bodiless method may hold NO literal or read-only group (L:19874-19879, 20304-20321). Recommendation: record 0076
   says bodiless methods (`fnptr_ext_<k>`, the declared function) carry the static-local `owns` atoms only, never
   LIT/RO groups (they are immutable, so the caller's frame is right). The dispatcher has a body and holds them as any
   holder; no lint change. If the encoder must print groups on bodiless methods, that is a STOP for me (it is an
   assumed permission).
3. **A user predicate over a structure with a function-pointer member** is not in §1's lists. [R] The lint refuses its
   body (L:6204 "neither a `bool`, an enumeration nor a type with a fixed integer range"). Build (Part C, ~15 lines: no
   range line, as `bool`) or pin with home M8 in the encoder? I have no preference on the form; it must be one of the two.
4. **Part N1's emitted text:** recommendation in section 4 (write rows over the cell's text directly, no temporaries),
   and S62 (c) should fix the leak exemption's text, which I cannot write a rule for yet.

`function-type` needs **no lint change**: `MAP_CATEGORIES = rt.DRIVER_CATEGORIES | {"internal"}` (L:415) [R]. The plan
assigns it to me; the edit is in `scripts/run_tests.py`, which is not my file.

## 1. Method stems

Today no rule refuses an unknown method name. `fnptr_ext_3` / `fnptr_call_3` (and `fnptr_anything`) are judged as
generic methods [R: rules keyed by `d.kind`/`has_body`/`__wf`/`alloc_`/`program_start`].

| Where | What it does | Today with `fnptr_*` | Part A change |
|---|---|---|---|
| L:21622-21628 | bodiless method needs `trusted-contract <reason>` | ext: any reason passes | for `fnptr_ext_<k>` pin the reason `a function this unit did not convert to `...`: another unit's proof` |
| L:21856-21885 | `decreases`; `_` only bodiless+tagged | right for both | none |
| L:17475 | type witness only on `program_start`, `f_`, `pg_..__wf` | **refused** (lowering writes the comment for struct-pointer formals/results, lower.cpp:33376) [I that dispatchers get it] | admit `fnptr_call_`, `fnptr_ext_` (and `__wf`) |
| L:17562, 17574 `_WITNESS_METHOD_PREFIXES`; L:12978, 17198 | which heads' witness entries are read and required | not read: union of counts (more lenient), a dropped entry unnoticed | add both stems |
| L:21289 `_held_lend_context_ok` | a held-group lend amount may be an argument of `f_...(` only | **false refusal** for `fnptr_call_<k>(.., A, fp)` | admit `fnptr_call_[0-9]+` |
| L:2899-2933 `lint_globals` | global facts first `requires`, all methods | applies; right | none |
| L:19754 / 20148 literal, read-only holders | fixed point over calls; bodiless holds none | dispatcher = holder of its implementers' groups; right | none (decision 2) |
| L:14711, 9371, 18080 | `X__wf` finds base `X` | works if the K check method is `<stem>__wf` | none |
| L:19922 (`f_main__`), 4840/5204 (`f_malloc`), LEMMA_* (L:18401), 19588-19608 | specific `f_` shapes | not matched; right | none |
| `lint_mutate.py`:347 KINDS | mutant families by prefix | "other" | add the two stems |
| `lint_mutate.py`:2291 | `c_built` = `f_` or `program_start` (witness-added-* class) | wrong class (would mutate a head that may carry a witness) | add stems |
| `lint_mutate.py`:671 `_CALL_STMT` | call mutants on `f_` calls | dispatcher calls skipped | add `fnptr_call_` |
| `viper_mutate.py`:353 `CALL_LINE_RE` (test-mutator's) | termination rows at a call of `f_` | skipped; no cycle may hold the dispatcher (item 7) | none needed |

**New positive rule (Part A, `lint_fnptr`)** [I: exact spellings from the emitted text]: a method whose name begins
`fnptr_` is exactly `fnptr_(ext|call)_(0|[1-9][0-9]*)` or `..__wf`, else refused.
- `ext`: bodiless, tagged with the pinned reason, never a body.
- `call`: body, no trusted tag; last formal `Int`; a `requires` that it is non-null; the body's calls are only `f_`
  methods and `fnptr_ext_<same k>`; each branch condition is `<that formal> == N`, N a distinct positive literal; the
  fallback calls `ext`.
- `ext`'s formals, `requires` and `ensures` equal `call`'s without the non-null `requires`. **This is the one that
  matters:** `ext`'s `ensures` are ASSUMED and Silicon checks none of them; an `ensures` of `ext` that is stronger than
  K's (or `false`) makes the fallback path vacuous and the dispatcher still verifies.

## 2. Field prefix `fn_`, its flag, and every `enum_` test

`_leaf_kind` (L:4820-4827) returns `int` for `v_fn_1_cb` [R]. `FIELD_DECL_RE` (L:1363) reads any suffix with any type.
Recommended single predicate: `is_fn_suffix = re.fullmatch(r"fn_[0-9]+_[A-Za-z0-9_$']+")`, field declared `Int`
(a `Ref`/`Bool` one refused); `_leaf_kind` returns `fn`. No existing integer, bool, `ptr_` or `enum_` suffix starts
`fn_` [R]; `ptr_fn_...` (pointer to a function pointer) starts `ptr_` and stays a pointer.
The flag `d_fn_...` needs nothing: the flag rules are by `d_<any>` (FLAG_ASSIGN/FIELD_FLAG L:21941-21949, KEPT_ROW) [R].

### 2a. Silent direction: a bogus range on a function pointer is ACCEPTED today

| Where | Today | Change |
|---|---|---|
| L:11660-11701 `_std_type_range` (and L:13096 `_block_type_range`, used by block/range/pure rows) | any of the 10 standard ranges accepted on `v_fn_`, in bodiless `requires`/`ensures` too | `fn_`: False |
| L:1751-1758 `_own_int_range`, via `leaf_value` L:1761-1776 (`program_start`) | a standard range accepted for an unknown value; any literal (negative too) for a known one | refuse every range; literal must be >= 0 |
| L:14074-14102 `_type_range_problem` (fact (a) of a `__wf` ghost) | standard range accepted | `fn_`: "no type range", as `Bool` |
| L:13332-13337 carried row "range"; L:13613, 13659 | accepted by shape, no suffix test | loop invariants are checked rows, so loud, not silent [I]; refuse for tidiness |
| L:17315 `lint_integer_range_consistency` | judges `fn_` as an enumeration | none once ranges are refused |

### 2b. Loud direction: correct Viper (no range) is REFUSED today

| Where | Refuses | Part | Change |
|---|---|---|---|
| L:1774-1776 + 2815-2830 scalar/leaf `program_start` row | unknown fn global/leaf with empty value (C tentative, C++ extern) | C | `mid == ""` good for `fn_` |
| L:2044/2047, 2234, 2451-2458, 11022/11024 (`!= "Bool"` exemptions) | unknown fn array/matrix/leaf with no quantifier | R | a `no_range(t, fields)` helper = Bool or `fn_` |
| L:2620-2634 member array of structures with array leaf (no Bool exemption at all) | same | R | same |
| L:2449-2455 `trailing_bool` | only TRAILING range-less leaves skipped: `struct { int (*f)(int); int arg; }` unknown array would misalign the quantifiers | R | skip by leaf, not by tail [I: needs the emitted order] |
| L:4941-5024 `view_problem`; L:4968, 4987 | `malloc`/`calloc`/`free` view of a struct with an fn member or member array wants a range line | C/R | `fn`: no fact row, array leaf has 2 rows, as `bool`; zero literal `0` already right (L:5036) |
| L:16440 `pure_requires` form Min (`!= "v_bool"`) | the `pure` comparator over an fn array (item 10) "needs its element-range line" | R | exempt `fn_` |
| L:6155-6208 `pred_body_problem`; L:5691 | predicate over an fn member | decision 3 | if built: no range line |

Checked and needing no change [R]: `zero_literal`/`ZERO_LITERAL` (by field type, `0`), `alloc_<t>`, `alloc_struct_`,
`alloc_arr_`, `zero_arr_`, `copy_arr_` (no range rows; L:10134 splits the suffix against declared fields),
`array_view_problem` (closed `ARRAY_VIEW_SUFFIXES`, counted heap is not built), getter wf ranges (L:8749-8775 give `fn`
no ghost row), REF_FIELD_END/LOAD_FIELD (`ptr_` only), domain/axiom rules.

## 3. `MAP_CATEGORIES` and the copies of the category list

| Copy | Line | Owner |
|---|---|---|
| `run_tests.py` `DRIVER_CATEGORIES` | 385-389 | harness (not me) |
| lint `MAP_CATEGORIES` | L:415 | derived, no edit |
| `test_run_tests.py` `PINNED_DRIVER_CATEGORIES`; a second literal list; `len == 22` | 13620; 3146-3150; 13641 | harness |
| record 0011 item 10 table; `tests/README.md` table (compared by test_run_tests.py 17306-17311) | ~248; ~470 | orchestrator / harness |
| `doc/.../error-messages.adoc` section and example (`check_doc_examples.py`:1273-1290) | | docs |
| `test_lint_viper.py` 410-414 | derived | none |

No category list in `src/` (free strings in `meta`) [R].

## 4. Part N1: the predicate rules

What is assumed (so must be exact): the contract clauses and the leak rows' exemptions. Body `assert` rows are checks:
looseness there cannot prove anything, only the existing name-level discipline is needed.

| Rule | Accepts today | N1 needs | Writable now? |
|---|---|---|---|
| `PRED_ACC_RE` L:5515, `pred_arg_root` L:5564 | `_IDENT`, or list link `loc(member(F,k),0).v_ptr_struct_T` (`PL_` only) | `F.v_ptr_struct_T`, F a `Ref` formal, user predicate | yes |
| clause rules L:6774-6860 (`x != null`, guarded liveness) | text of x | same text rules work for the cell text; add the root condition | yes |
| atom beside an instance, liveness rule L:6995-7110 | only `acc(P(x), write)` and units' own `.lv`; list segments via `_is_block_site_of` L:6303 | exactly one `owns(*F)` segment per instance over F's cell: `F != null`, WF(F), offset, `acc(F.v)`, `acc(F.d)`, `F.d`, value WF [+ guarded WF_S], `acc(lvloc(block_of(F)).lv, amt_k)`, earlier in the same clause list; in `ensures` also the `== old` tie | yes, as a segment identifier (emitted form as in `s41_c_main_holds_ok.vpr`:86). `acc(F.v)` without amount separates `owns` from `reads` |
| `PRED_PERM_ROW_RE` L:5516, `PRED_PERM_NONE*` L:5521/7443 | identifiers | cell forms: `R.v_ptr_..` and `loc(member(v,k),0).v_ptr_..` | yes (checks) |
| `PRED_PERM_LINK_ROW_RE` L:5554, read first at L:6846 | intercepts `perm(P(loc(member(v,k),0).v_ptr_..))` as a NESTED-instance held row | the `&v->m` call rows have this very text; refused unless the edge happens to be nested | yes: admit as a held row when the next call passes `loc(member(v,k),0)` to such a formal; same text, two meanings, both checks |
| getter applications L:8984-9148; measure L:7654-7714 | guard terms textual; `ok` wants a local name; measure wants "a bare formal" | cell argument in both | yes |
| `PRED_PERM_LE_ROW_RE` L:5533, `expected_le` L:7117-7150 | formal/result name | cell form, keyed (pred, cell) | yes once the text is known |
| **`PRED_FORPERM_ROW_RE` exemption L:5505, checked L:7152-7178** | `x == a`, names found by `findall` of identifiers | item 16: "reads the cell at the return" | **no.** I do not know whether the row holds a heap read `x == F.v_ptr` after `label l_end`, or a snapshot local (then `list_snapshots`, record 0071 item 12, is the precedent and the snapshot binding must be pinned). Note: `findall` must not be reused: on `x == p_n__0.v_..` it yields `p_n__0`, which would exempt the wrong pointer |
| separation row `lvloc(block_of(n))` vs `(*n)` | names no predicate: generic `assert` | presence is not a lint rule (viper_mutate) | nothing to write; the lint CANNOT see that item 14 is safe without it |

**Design [I].** One argument grammar (`cell_arg`: `R.v_ptr_struct_T` | `loc(member(v,k),0).v_ptr_struct_T`) used by every
row regex, one new segment identifier for `owns(*F)`, and the exemption last. Ask the il-analyst to write body rows and
exemptions over the cell's text (no temporaries): then the lint matches them textually against the contract.
**Size [I]:** lint 150-250 lines, tests 300-400. **Risk:** the exemption (unknown text); the atom-beside admission
(soundness: a too-wide segment admits an infeasible `requires`, which verifies vacuously); N2.
**N2 (`&x`)** [I]: `x` becomes a cell, so EVERY row that names `x` becomes a row over `v_x.v_ptr..`: `PRED_FOLD_RE`,
`fold_value_row`, `_PRED_LINK_ARG` roots (`loc(member(v_x.v_ptr.., k), 0)`), counted pair rows. That is a much wider edit
than N1; if the lowering instead binds `t__k := v_x.v_ptr..` and writes rows over `t__k`, the lint needs almost nothing
for body rows. For N2 (and only there) I would take the temporaries. Decide from S62 (e)'s text.

## 5. Tests and mutation operators

| Area | Pins today (`test_lint_viper.py`) | New, per part |
|---|---|---|
| stems, tag | `BodylessTests` 244; `TerminationClauseTests` 945; `WitnessTests` 18311 (18479: which heads); `HeldLendTests` 36242 | A: `FnptrMethodTests`: unknown `fnptr_` name; ext with a body / call without; wrong reason; ext `ensures` differing from call's (stronger, `false`, a clause added, dropped); branch calling another k's ext; `== 0` / duplicate N; witness on both heads; lend argument |
| category normalisation | `MapFormatTests` 393 | A: `function-type` outside a branch refused; inside a branch each pinned category still refused when wrong (a `permission` row tagged `[leak]`) |
| `fn_` fields | `GlobalsTests` 3159 (3258, 3269), `StructGlobalTests` 3532, `ArrayGlobalRowTests` 9946, `PartEBoolLeafUnknownTests` 17637, `HeapViewTests` 4500 (4656), `PartDHeapViewTests` 12111 (KINDS 12304), `RangeAtomQuantifierTests` 7264, `PureRequiresMinTests` 9273, `PredicateLeafTypeTests` 22752, suffix loops 2417, 21051 | C/R: for each 2a site a range on `v_fn_` refused; for each 2b site the range-less form clean and its twin refused; `v_fn_` declared `Ref` refused |
| predicates | `PredicateRuleTests` 21922; `GetterRuleTests` 22293 (22359); `RecursivePredicateTests` 22864 (23156-23186: liveness, atom beside); `LeakRow*` 23336-23626; `GetterApplicationTests` 22581 | N1: `reads(*n)` refused; owns of another pointer refused; segment after the unit, guarded, doubled, missing a line; cell of a local or result; exemption wider than the `ensures`; getter/measure over the cell |

`lint_mutate.py` (the list of 347/2291/671 above), new classes: `fn-range-added` (trusted rows), `fnptr-ext-ensures-changed`,
`fnptr-ext-tag-dropped`, `function-type-moved` (map), N1: `owns-segment-conjunct-dropped/added`, `exemption-widened`.
Token check (`scripts/viper_tokens/`): no change; the new names are plain identifiers and no new keyword or symbol is
expected [I]; `allowed.txt` holds no identifiers [R].

**Sizes [I]:** Part A lint 100-150 lines + 250 of tests; Parts C/R lint 80-120 + 200; N1 as above.

## Not checked

No lint or test run; no emitted Viper of any new shape exists; `lint_heap_token`, `lint_lemmas`, `lint_loop_*` were not
read for `fn_` (item 2 refuses function pointers in ghost code; loops over fn arrays in Part R need one more pass when
the first emitted text exists).
