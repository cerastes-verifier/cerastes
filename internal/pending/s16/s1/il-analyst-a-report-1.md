# S16 session 1, il-analyst-a, report 1: table T-A (question 727), phase 1

Base: frozen binaries `S/frozen/base` (commit `47dbeef2`). Paths: `S` = `build/s16/s1` of the s16 worktree, `A` = `S/il-analyst-a`,
`L` = `src/vir/lower.cpp`. [R] = read in code or in output produced this session; [I] = inferred. No edit of `src/` or `tests/`.
"Hand-edit" = the emitted `.vpr` rewritten by script (`A/forms.py`, `A/handb.py`) and run with direct Silicon (`A/sil2.sh`).

## 0. Outcome

**Rule A as written is unsound. STOP for the record's text before Commit R.** It drops the block clause under a cover whether or
not the covering implicit atom hands the block over. In question 727's own shape (`int **`) it does not: the implicit
`p == NULL || owns(*p)` gives the cell only.

[R] `A/p/p2.c` (the planning's contract; `int *c = NULL; int **q = make(&c); if (q != &c) { free(*q); }`; where `q == &c` the
block of `*q` is owned by contract and dropped):
- base: `p2.c:13: error: invalid-free: frees *q` (both modes). It does NOT verify today: `free(*q)` is a false alarm;
- hand-edit `!cov ==> clause` (rule A): `Silicon finished verification successfully` = **wrong program verified**;
- hand-edit of the narrower drop (clause as written): `Assert might fail ... (forperm t: Ref [t.tok] :: false)` = `leak`.

[R] The correct caller `A/p/p4.c` (`make(&c); free(*q);` on every path): base `invalid-free`; rule A `invalid-free` (still a
false alarm); narrower drop verified.

**Recommended rule** ("drop only where the covering atom carries the block"), section 6b. It keeps answer 781's both sides,
leaves the suite's Viper change exactly as rule A's (section 5), and needs no new row kind, no `inhale`, no axiom.

## 1. T-A rows

| Row | Holds? |
|---|---|
| 1: 9517 / 24387 guard, `cov` as `cov_of` gives it, "A as written" | Sites: yes. **The form: no** (p2). `cov` must be the disjunction over the CARRYING terms only (6b). Outside the table: stop. |
| 2: another reader with a wrong program | none found beyond closure_cover's own (section 7); static-local two-file case is question 726 |
| 3: the same, no wrong program | leaf cover 15497, output-atom readers: unchanged; a line in `m8.md` |
| 4: wf pairwise assert not under `!cov` | **Holds**: unchanged, pin it (section 4) |
| 5: the "before" body does not verify today | **Does not hold**: it verifies (b1, b1o). (ii) is built |
| 6: `cov` cannot be stated / new row kind / body kind not told | no |

## 2. Readers (item 1, item 2)

[R] Searched `grep -rn "closure_cover\|\bcov_of\b" src/`: only `L` (and one comment in `selftest_cases43.inc`).

`closure_cover` (L 24323-24349; returns `true`, never the condition) has three readers:

| Reader | Today, body | Today, no body | Caller receives | Rule's change |
|---|---|---|---|---|
| 9517 (`block_atom`, `CMode::Method`; Call/Ret return at 9463-9486, Wf at 9508) | conjunct `true` | conjunct `true` | nothing | section 6b |
| 24004 (`leak_exemption` via `closure_cover_ret`) | site exempts nothing | not called (no return) | - | only mixed/uncarried |
| 24387 (`block_returns`) | site guard `false` | no body | - | guard `g && !C` |

24387's guard `g` governs **all** of the site's rows: the hold rows (`block_rows`, L ~24420-24450, array rows through `adda`
included), the separation from every other `ensures` block site (L ~24455), and the separation from every `ensures` atom
(L ~24465-24490).

Today's lines: [R] `A/out/p2.c23.vpr:47` `ensures (!(res.v_ptr_int == null)) ==> true` (bodiless `make`);
`A/out/b2.c23.vpr:41` the same for a body, `:75-86` `assert false ==> ...`, `:92` `assert forperm t: Ref [t.tok] :: false`.
With `char **` (control, `A/out/p1c.c23.vpr:43`) the conjunct is the whole clause and `use` reports `leak`.

Other `cov_of` readers (none drops a block; none changes): 13072 (`!cov ==> distinct`, output atoms), 13228 (output atom's
permissions under `!cov`; facts too under a leaf cover), 15497/15501 (routes a read of `*res` to the leaf's value), 23038
(output atom's return rows under `!cov`), 24343 (closure_cover).

**Item 2.** At most ONE output atom matches a site: two on one place or overlapping places are refused ([R] `A/p/m1.c`
"`owns` of the same parameter twice in an `ensures`"; `m3.c` "name overlapping places"). SEVERAL implicit atoms can cover it;
`cov_of` already returns their disjunction, and `closure_cover` must use a disjunction (6b). Today two `owning` parameters of
the result's pointee type break the contract itself: [R] `A/p/m2.c` (no body) and `m4.c` (body): `internal check:
well-formedness of the contract of make (cerastes bug ... insufficient permission to access res.d_ptr_int)`, exit 3. A
pre-existing defect, fail closed, not of this lane.

## 3. Unverified bodies (item 3)

[R] A function is verified iff `!pure && !predicate && body != nullptr` (`src/vir/vir.h` 1221-1225). Without a body it carries
`trusted_reason` (vir.h 1203): declared only, `noreturn` declared, system-file definition (`encode.cpp` 6827-6840 `verified_body`
null outside a verified file; 10226-10236), library contract (`lib->reason`), heap views (31663; their block site has no load,
so never a candidate). `pure` and predicates have no `owns_block` in a contract closure_cover sees; a lemma has a body. So at
9517 `cf_->body == nullptr` tells them (L 33665). No kind that cannot be told. [I] `fnptr_*` methods exist on `m4.7` only; not
examined here.

## 4. The wf method (item 4)

[R] L 36017-36101: the pairwise assert of a contract without a body is under the clauses and both sites' guards, not under
`!cov`, and `block_atom` in Wf mode returns before 9517. So it is unchanged by any form of the rule.
- [R] `A/p/s1.c` (owning field on parameter's and result's structure, no body): `permission: the contract of make returns
  p->data and r->data as owned blocks, but they may be the same block`, plus `... without saying it is the one its requires
  took (write p->data == old(p->data))`; that tie is itself refused (`s4.c`, `unsupported_expression`, the implicit atom is
  guarded); `r != p` is refused too (`s2.c`). Row 4 holds: such a contract is unusable today and after. Pin it.
- **Double receipt** [R] `A/p/d4.c` (written `owns(*p)`, `*p == old(*p)`, block clauses on `*p` and on `*r`):
  `permission: the contract of make returns *p and *r as owned blocks, but they may be the same block` (exit 1). So no caller
  gets the block twice under a verdict `verified`, under either form.
- [R] `p3.c`/`p3b.c`: a contract that also says `ensures(r, r == p)` is refused (`unsupported_annotation`, 0052 item 2a).

## 5. V-A lists and line kinds (item 5)

**Text rule** (not `assert false ==>` alone: constant guards write that too, e.g. `owning_field_guarded_reads_free`): a method
`f_*` with an `ensures` conjunct `==> true` (`A/vafind.py <vpr dir>`); (2) if it has a body, (1) if not. A bodied one also has
`  assert false ==> ` / `  assert (false && ` rows.

[R] `A/vafind.py S/base/vpr` over the complete baseline (12830 files expected, 0 missing):
- **V-A (1): none** (no method without a body drops a site).
- **V-A (2): five tests, both modes** (`A/va2-list.txt`): `tests/memory/owning_field_cover.c`,
  `tests/memory/owning_field_static_return.c`, `tests/memory/negative/owning_field_cover_caller_free.c`,
  `…/owning_field_cover_fresh_leak.c`, `…/owning_field_static_return_free.c`. Method `f_where__0` / `f_pick__0`, 1 conjunct and
  12 rows each. No doc example, no long test.
- Self-test (`S/base/st`): 3 cases, `owning_cover_closure_dropped`, `owning_cover_closure_once`, `owning_cover_pick_leak`.
- All are carried covers (a `static` structure with an owning field): **none leaves the drop under the narrower rule**, so
  its list is rule A's list.

**Line kinds for `classify_va.py`:**
- (2), all of V-A (2): each row `assert false ==> X` becomes `assert <G && !(C)> ==> X`; `assert (false && Y) ==> X` becomes
  `assert (<G && !(C)> && Y) ==> X` (G = the site guard, C = the cover). Postconditions and the leak row unchanged. Rule: the
  base line with the `false` of a guard replaced by one parenthesized expression.
- (1), none in the suite; in new tests: the postcondition's `true` becomes the clause (uncarried) or `!(C) ==> clause` (carried).
- Uncarried bodied site (new tests only): postcondition `true` -> clause; rows `false` -> G; leak row `:: false` gains the
  term `G && offset_of(q) == 0 && t == loc(block_of(q), (-1))`.

[R] The five tests with rows under `G && !cov` by hand: `cover`, `static_return` verify; the three negatives report the same
errors as their base Viper (Silicon, one run each). Times base / new: 21.2/16.7, 4.8/4.9, 11.7/11.8, 11.5/22.1, 8.0/6.5 s (all
within §4's 1.5 x + 10 s).

## 6. The "before" probes (item 6)

| Probe (`A/p/`) | Base | rule A (ii) / (i) by hand | narrower drop by hand |
|---|---|---|---|
| `p1.c` planning's program | **verified** (wrong), c23 and c++20 | leak | leak |
| `p1c.c` `char **` control | `leak` at :12, both modes | (not a site) | - |
| `p2b.c` `make(&c)`, nothing freed | verified | leak | leak |
| `p2.c` free only where `q != &c` | invalid-free | **verified (wrong)** | leak |
| `p4.c` correct, frees `*q` (`make(&c)`) | invalid-free | invalid-free | verified |
| `p5.c` correct, frees `*q` (`make(NULL)`) | invalid-free | verified | verified |
| `b1.c` returns `&g`, `g = &x`, under `owns(g)` | **verified** (wrong) | permission at return | permission |
| `b1o.c` `*o = &x; return o;` | **verified** (wrong) | permission | permission |
| `b2.c` `*p = malloc` (set), `return p` | leak (false alarm) | leak | **verified** |
| `b2b.c` `*p = NULL; return p` | verified | verified | verified |
| `b3.c` `*o = malloc` (set), `return o` (cover false) | leak | leak | **verified** |
| `st1.c` static NON-owning field, hand-written clause, block held, `return &s` | leak (false alarm) | leak | verified |
| `st2.c` the same with `s.data = &x` | **verified** | verified | permission |

b1, b1o: the "before" body verifies today, so (ii) is built (row 5 not triggered). **The plan's pre-registration "one that
returns a fresh block there (reported, as today)" holds only for a carried cover**; in the `int **` shape the block is the
caller's by contract, and the narrower rule verifies it (b3).

[R] `st2.c` + `st2d.c` (the same contract declared only; the caller does `free(q->data)`) both verify TODAY: two verified units
whose whole frees `&x`. Rule A does not close it; the narrower rule does (st2 is then refused). The owning-field form of the
same two-file case is question 726 [I, not probed].

## 6b. Who holds the block where the cover is true

**(1)** Section 0: verifies under `!cov ==> clause`; wrong.

**(2) Can the code tell? Yes.** An implicit atom j hands a block over only through `ensures` block sites of its own list (the
encoder's closure, `encode.cpp` 9030-9990 `apply_owning_closure`/`close_source`, or a written clause merged in its place), and
the lowering has them: `blocks_of(*cf_).sites` with `atom_place`. The closure exists for owning leaves only and not for a
marked atom (9609-9618, 9636-9660), so **look for the site, never infer it from the type**.

**Proposed record text.** For the block site b under output atom o: for each term of `cov_of(o)` (an implicit atom j, and for a
leaf cover one leaf l), j *carries* b iff j's list holds an `ensures` block site b' with `atom_place(b')` = (j's root, j's path ++
l's path ++ b's steps after o's path) in the closure's shape (j's guards, then the null test of its own pointer). C = the
disjunction of the carrying terms.
- C empty: b is an ordinary block site (contract conjunct as written, return rows under its guard, exempts in the leak row).
- C non-empty, verified body: conjunct `true` when no term is uncarried (today's), else `!C ==> clause`; return rows under
  `g && !C`; the leak row exempts nothing when no term is uncarried, else `g && !C`.
- No verified body: conjunct `!C ==> clause`.
[I] A user-written b' with another guard is not a carrier; b then stays beside it, and the wf assert or the return separation
row reports the pair (fail closed). Not probed.

**What it does:** a body returning `p` with a block in `*p` is no longer reported (b2 `leak` -> verified); it hands the block
out. A body returning `&s` of a `static` whose field is not owning, clause written by hand: holding the block, verified
(st1); not holding it, `permission` (st2; verified today). V-A (2): no suite program leaves the drop (section 5).

**(3)** [R] Table of section 6, "narrower drop" column: p2 reports `leak`, p4 and p5 verify.

**Rule A as written vs. the narrower drop: the narrower one is right.** Counterexample to A: p2. No counterexample to the
narrower drop found: p1/p2/p2b report `leak`, b1/b1o `permission`, p4/p5 verify, double receipt is stopped by wf (d4).
On main, "never drop on a function without a body" gives the same verdicts (a carried cover there fails wf, s1); **do not
write it that way**: on `m4.7` wf draws no pairwise assert for a block site rooted at a `static` local, and dropping nothing
could hand a block over twice.

## 6c. Cost (plan §4): three calls are over 60 s

A caller of a contract without a body that passes the address of real cells (`int *c; make(&c)`), each result freed; the
narrower (= "clause as written") form; one run each, two Silicon provers:

| calls | arguments | clause as written | `!cov ==> clause` |
|---|---|---|---|
| 1 | `&c` | 3 s | 3 s (error: false alarm) |
| 2 | `&c`, `&d` | 15 s | 8 s (errors) |
| 3 | `&c`, `&d`, `&e` | **101 s** (load 3; 139 s at load 9-16) | **174 s** (errors; load 9-16) |
| 2 / 3 | `NULL` pointers | 4 s / 12 s | 4 s / 13 s |

So lane A's three-call test with real cells would exceed §4's 60 s ("stop and ask"), under rule A as much as under the narrower
rule. Base has no comparison (the clause is dropped there). Probes `A/p/p6.c`, `p7_*.c`, `p8_*.c`.

## 7. Other readers (item 7)

[R by reading; no dedicated 30-minute run] The closure pass closes `owns` atoms and block sites only, never `reads` or `live`
(`encode.cpp` 9030-9037, 9938-9990), so there is no `reads` closure to drop. 15497 routes a value read; 13228 / 23038 skip a
covered output atom's permissions and rows, which the implicit atom supplies. No wrong program constructed through any of
them. `m8.md` line: "S16 T-A: the leaf cover's readers were not attacked beyond reading".

## 8. M4.7 (item 8; read with `git show m4.7:`)

- [R] `may_cover` (m4.7 `L` 12534) excludes only a not-handed-out `static` local's atom on a function without a body;
  `cov_of` (12560) still returns the disjunction, and also sets `*leaf` for two `static` covers. `closure_cover` (24543) is
  textually main's. The rule reads whatever `cov_of` returns: compute C inside that same loop, so `may_cover` applies.
- [R] Record 0076 item 8 (B) refuses a handed-out local whose atom can cover an output under which a block is held, because
  "the lowering drops the block of a covered output". Under the narrower rule an uncarried block is handed over, so that
  reason is gone for uncarried covers; (A) (the local brings a block) is separate and stays.
- [R] 0076 item 8 "The blocks they bring": no tie, guard or pairwise row for a block site rooted at a `static` local on a
  method without a body. Carried covers must therefore still be dropped there (6b's last sentence).

## Decisions needed (orchestrator / advisor)

1. Take 6b's rule in place of §2 A (recommended; it keeps both sides of answer 781, changes the suite's Viper exactly as A
   would). It reverses nothing the owner said, but b2/b3/st1 go from `leak` to verified and st2 from verified to `permission`,
   all outside the suite.
2. The test list: the fresh-block body expectation (b3) and the correct-caller tests follow section 6's last column.
3. §4 for three calls with real cells (6c): register at most two such calls (15 s), or three with `NULL` arguments; a
   three-real-cell test is over 60 s.
