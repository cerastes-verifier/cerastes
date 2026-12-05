# H1, the lowering side (il-analyst-2; READ ONLY; HEAD 13720dfe)

Evidence class: everything below was READ in `src/vir/lower.cpp` (31,787 lines), `src/vir/vir.h`, `src/vir/check.cpp`,
`src/viper/selftest*.inc`, and the emitted Viper under `build/m4.5e2/s4/final/regen`. I ran nothing (no build, no test,
no Silicon), so every statement of the form "Silicon reports X" is marked UNCLEAR unless an existing test's `expect:`
line says it. Lines are `lower.cpp` unless a file is named. "Excerpt" means text I read at that line.

Names used (the orchestrator reconciles with `h1-design-edg.md`): **counted atom** = an `OwnsBlock` `Atom` whose `Expr::b`
is the count; **counted view** = a function whose `ensures` has a counted atom on `Result`; **array-allocated** = item 17's
test; **length-generic** = the rows over `[0, len(block_of(p)))`.

## 0. The shape in one page

- A counted view is a trusted, bodiless allocation view with ONE `Int` parameter `n`, a `requires 0 <= n`, and an `ensures
  r == NULL || owns_block(r, n)` where the atom carries `n` in `Expr::b`. No new `Function` field.
- `Lowerer::run()` (line 893) computes `array_alloc_` (a set of types) before `function(f)` runs. With the set empty every
  new branch is dead and every emitted byte is unchanged (the byte-for-byte promise; the check is `if (array_alloc_.empty())`).
- Four sites become length-generic for an array-allocated type: the free view's `requires` (block_conj), the free call rows
  (block_rows, dealloc), the sequencing record of that call, and the loop place of a pointer local. Three sites get a new USER
  row (`len == 1`) instead of the `internal` row they have now: block_rows non-dealloc, the three owner value rows, the
  written-site/owner loop entry rows. One site is turned off (`flag_follows`, a false alarm and never unsound).
- Loud first: step A of the build adds `array_alloc_`, the counted atom, and an `internal_error` at every site above while it is
  still untaught (the pattern of `block_cells`' `arrays_ok` guard, lines 8743-8758). The only way to reach step A is a VIR
  self-test case, because the encoder still refuses every counted size.

## 1. The VIR shape of a COUNTED view

**What changes in `src/vir/vir.h` / `vir.cpp` / `check.cpp`** (the edg-backend note should build exactly this):

1. `Expr::b` of an `Atom` of kind `OwnsBlock` is the count: an `Int`-typed `Formal` of the view (type `n`'s IntType).
   Today `b` is unused for `OwnsBlock` (only range atoms set it: `Builder::range_atom`, vir.cpp:1000, "e->b = count").
   New `Builder::counted_block_atom(const Expr* ptr, const Expr* count, SrcLoc)`: `Builder::atom(OwnsBlock, ptr, -1, loc)` then
   `b = count`. `c_text` stays `owns_block(<ptr text>)` (the spelling the messages use; the count is never printed).
2. The view (per the encoder's `heap_view`, encode.cpp:22106): `Function` with `allocator == Platform`, `ret` a pointer to the
   scalar, ONE parameter `n` (type: the encoder's choice; lowering reads only `Formal 0`), `requires_` = `0 <= n` (an ordinary
   clause, which lowers as today and is asserted at the call as an ordinary `precondition` row, which is unreachable in a
   correct program because the encoder's `n * sizeof(T)` conversion row precedes it: record 0065 item 16, "no `0 <= n` row is
   added"), `result_init = RefToUninit`, `deallocates = false`, `trusted_reason` "... typed view: an array of int ...",
   `ensures_` = `r == NULL || owns_block(r, n)` (the `isnull || atom` of heap_view today with the counted atom).
3. NOT a new `Function` field: "counted view" is derived (`counted_view(f)` = some `in_ensures` site of `blocks_of(f)` has
   `site.atom->b != nullptr`). The free view stays `deallocates` with an UNcounted `requires owns_block(p)`; whether its rows
   are length-generic is decided by the pointee (section 2), not by a mark.
4. `check_program` (check.cpp): at 4533 (`if (e.atom == AtomKind::OwnsBlock)`), `e.b != nullptr` is accepted only when ALL of:
   in an `ensures` of a function that is bodiless and trusted (`f.body == nullptr && !f.trusted_reason.empty()`),
   `f.allocator == Platform` (a vlibc counted view is not built: vlibc's token rows read two values, 9108-9133; refuse it),
   `f.result_init == RefToUninit` (calloc is M8), the operand is `Result` of a pointer to a SCALAR (not struct, pointer, array),
   `e.b` is `Formal` of an `Int` parameter, `sub(e.b)` passes (the walker at 4535 only subs `e.a`; add `e.b`), and no
   `ensures` of the function has a second block atom. Everything else with a `b` on `OwnsBlock` is an error "a counted
   owns_block outside an allocation view (record 0065 items 16, 21)". Optional backstop: the first `requires_` clause is
   `0 <= Formal 0`. `result_init` is checked at 2232-2256 and `deallocates` at 2259-2283; the counted rule goes beside them.
5. T3/T4 on this side: the lowering has no cache of views (it lowers `Function`s); the encoder's `heap_views_` key
   (routine, pointee) must gain "counted" (encode.cpp:22113-22117). T4 (`allocation_view` discards the size) is answered
   structurally: a counted view cannot exist without a count `Formal`, `check_program` refuses it.

**What lowering does with it** (lower.cpp):

- `block_atom` (8976) is the one place a block atom becomes Viper in a contract. It has `e` (the atom). In `CMode::Method`
  (the default fall-through at 9047-9063) it calls `block_conj(p, pt, text, mode, kept, vlibc)` (8862); give `block_conj` one
  more parameter `const E& count` (null: today's text) and compute it in `block_atom` as
  `lower(*e.b, env, guard, gdep, fl).e`, exactly as `range_atom_value` does for a range count (10692-10705: `const LV n
  {lower(*e.b, env, guard, gdep, fl)}` with `Full scratch`). In `CMode::Wf` (9015-9041) `block_pure` (8807) gets the same
  parameter: `len(block_of(p)) == count` replaces `block_lens`, plus the count's own `Dep`s. In `CMode::Call`/`Ret`
  (9005-9028) the atom is `true` and its rows are asserted elsewhere; a COUNTED site reaching `block_rows` (9081) is an
  `internal_error` ("a counted block site reached the rows of a call or a return: record 0065 item 21, M8"), because
  `check_program` allows it only on a bodiless view's `ensures` and `block_call_rows` reads only `requires` sites
  (`fb.nreq`, 9249-9262).
- Viper text of the counted view (derived from block_conj's order, 8862-8895; to be confirmed at the first emit; `res` is the
  method's result, the shape `range_perm`/`range_quant` already produce, so the lint's quantified shapes apply):

```
method f_malloc__N(n: Int) returns (res: Ref)
  requires 0 <= n                                    (the encoder's clause; message "precondition")
  ensures (res == null) || WF(res)                   (today's first ensures, unchanged text)
  ensures (!(res == null)) ==> ( res != null && WF(res) && offset_of(res) == 0
      && acc(loc(block_of(res), (-1)).tok) && loc(block_of(res), (-1)).tok
      && lvloc(block_of(res)) == loc(block_of(res), (-2)) && acc(lvloc(block_of(res)).lv)
      && len(block_of(res)) == n                                                       <- was `== 1`
      && (forall k: Int :: { loc(block_of(res), k) } 0 <= k && k < n ==> acc(loc(block_of(res), k).v_int))
      && (forall k: Int :: { loc(block_of(res), k) } 0 <= k && k < n ==> acc(loc(block_of(res), k).d_int))
      && (forall k: Int :: { loc(block_of(res), k) } 0 <= k && k < n ==>
             (loc(block_of(res), k).d_int ==> (-2147483648 <= loc(block_of(res), k).v_int && ... <= 2147483647))) )
```
  (`Uninit` mode, so no flags conjunct: `block_mode` 8947-8965 returns `Uninit` for a result with `result_init`.) Build it with
  `range_perm(res, int_lit("0"), count, "v_" + sfx)` (5730-5772) and `range_quant(res, count, nullptr, body)` (5819; its `off`
  null gives `lo = offset_of(res)`, equal to 0 under the earlier `offset_of(res) == 0` conjunct; use `range_perm`'s explicit
  `0` bound for the permissions and `range_quant` for the range line to stay on shapes the lint already admits).
  NB `count` appears under a binder only as the bound, never inside the trigger (the trigger is `loc(block_of(res), k)`).
- Where the cell type's field is named: `use_cell_type(pointee)` (3560) for `sfx`. It also sets `out_.memory`.
- A zero count: `len == 0`, the `forall` ranges are empty, `WF(res)` says `offset_of(res) <= len` with `offset 0`: holds. The
  token and liveness are still granted, so `malloc(0 * sizeof(int))` is a block with a token (a leak if not freed; C23 allows
  either; record 0065 item 16's "a count of zero gives a block of length zero" is what this states).

## 2. "Array-allocated type in a unit" (item 17)

**Where:** `Lowerer::run()`, line 893, right after `heap_ = is_heap_program()` (line 896) and the `vlibc_heap_` scan (898-913),
which is the exact precedent for a unit-wide pre-pass over `prog_.functions()` and `contract_block_atoms(f)`. Add
`std::set<const IntType*> array_alloc_int_; bool array_alloc_bool_ {false};` (next to `bool vlibc_heap_ {false}` at 31689) and:

```
for f in prog_.functions(): for site in contract_block_atoms(f): if (site.atom->b != nullptr) note(site.atom->a->type.pointee)
```
(`check_program` has already guaranteed a scalar pointee; "called or not" is satisfied by scanning all functions). Helper
`bool array_alloc(const Type& pointee) const` = `!array_alloc_int_.empty() || array_alloc_bool_` first (the whole feature is dead
otherwise), then `pointee.is_bool() ? array_alloc_bool_ : (pointee.int_type != nullptr && array_alloc_int_.count(pointee.int_type))`.

**The key.** Not `cell_suffix` (3502): it numbers an enumeration on first use (`enum_suffix_.size() + 1`, 3527-3540), so
querying it for every pointee at every site would renumber the Viper names of an existing program. `IntType` is interned by
(bits, is_signed) (vir.h Program::int_type, "interned by (bits, is_signed); the first name given wins"), so `long` and
`long long` share one pointer and one `cell_suffix`, which is record 0032's rule; an enum has its own `IntType` and its own
suffix. A pointer-equal key is therefore exactly a suffix-equal key. (If the builder prefers the suffix string, compute it
once in `run()` for the counted pointees only and compare strings; never call `cell_suffix` for a non-counted pointee.)

**Every lowering site that branches on it** (each with its section):

| # | site (function: line) | for an array-allocated pointee | section |
|---|---|---|---|
| S1 | `block_conj` 8862, `block_pure` 8807, called from `block_atom` 8976 | counted atom: `len == n`, quantified cells. The free view's `requires` (`cf_->deallocates`): no `len == 1`, quantified cells over `len(block_of(p))` | 1, 4 |
| S2 | `block_rows` 9081 (`dealloc` true; reached from `block_call_rows` 9249 via 9379) | token/offset/liveness rows as today, then the length-generic marked rows | 4 |
| S3 | `block_rows` (`dealloc` false: a call to an UNcounted `owns_block` callee, and `at_return`) | the `internal` lens row 9161 becomes a USER `permission` row | 3 (trap 8), 6 |
| S4 | sequencing: the callee `requires` block site registration 16867-16880, in the function `call` (16357) | one range access per site instead of one cell | 3 (T2) |
| S5 | owner value rows: `owning_rows` 5570 (locals), `global_owner_rows` 5293 (globals, `static` locals), `leaf_value_rule` 5405 (owning members); `owner_alias_rows` 4578 reuses `owning_rows` | add the `len == 1` user row | 3 (T5), 5 |
| S6 | loop entry/back-edge rows of an owner (`owner_rows` 28102) and of a written `owns_block` site (`wblock_rows` 27387); their automatic invariants `block_lens` at 27324 and 27998 | add the `len == 1` user row before the loop | 3 (trap 8) |
| S7 | heap place of a pointer local: `loop_places` 21952, heap section 22367-22650; entry/invariant/back-edge rows 24847, 24970, 25371 | length-generic range place (HeapArr generalized) | 4 |
| S8 | `flag_follows` 28045 (called at 28025 and 28294) | return `nullptr` | 3 (T7) |

Sites that read `block_cells` and need NO branch because they handle an uncounted site, which means one object, whose
`len == 1` S3/S5/S6 now guarantee: 4858, 8872 (non-view), 8999, 12845, 22122, 22515, 25056, 26999, 27206, 27254, 27285, 27451,
27604, 27971, 28150, 28291. (They keep their one cell; none is reachable with an n-slot block unless S3/S5/S6 is missed, which
the loud step turns into an internal error: see 3, "loud first".)

## 3. The traps, one by one

For each: site, today, change, test. "Loud first" = step A makes it an `internal_error` while the size check still refuses
counted calls, so a VIR self-test case that builds a counted view (the only way to reach it) demonstrates the loudness.

### T1 (UNSOUND if missed): `free` of an n-slot block checks and consumes slot 0 only
- Site: the free view's method contract = `block_conj` 8862, `block_cells` 8743 (scalar: `return {Cell {p, t, ...}}`, one cell),
  and the call rows `block_rows` 9081 (`for (const Cell& c : block_cells(p, pt, text, true))`, 9162: `may_write(c.recv, ...)` on
  the cell AT `p`).
- Today: `len == 1` at 8871 and 9161, one `acc(p.v_int)`, one `may_write`. With `len == n` and nothing else, Viper's call of
  `f_free` takes slot 0 only: `free(p); p[1] = 0` would verify, and a later `malloc` that inhales `acc(loc(b, 1))` again on
  top of the unconsumed permission is a contradictory state (inhale of more than full permission: Silicon treats it as
  `false` and everything after verifies; this is the vacuity side of T1; UNCLEAR as to Silicon's exact behaviour, not run).
- Change: S1 + S2 (section 4). Loud first: in step A, `block_cells` is not touched; instead `block_rows` (dealloc) and
  `block_conj` (a `deallocates` callee) call `internal_error(loc, "free of a block of an array-allocated type reached the
  one-cell rows (record 0065 item 17, trap T1)")` when `array_alloc(*pt.pointee)` and the rows are not yet taught.
- Tests: must-fail `p[1] = 0` after `free(p)` (expect `permission`: the precedent `tests/memory/negative/heap_consume_use_after.c`
  expects `permission`); must-verify `free(p)` of an n-slot block with every slot written and read; must-fail `free(p)` after
  a callee consumed `owns_range(p, 2)` (expect `invalid-free`, "frees `p` without owning all of it").

### T2 (UNSOUND if missed): sequencing registers one cell for a block site
- Site: `call` (16357), the `requires` block site loop at 16830-16880: `for (const Cell& c : block_cells(site, ptr, true))` makes
  one `Acc::Atom` per cell with `k.place = place_now(c.recv)`, no `count`.
- Today: `p[1] + (free(p), 0)` registers the cell AT `p` only; the read `p[1]` is another cell, so its `unsequenced` row is lost.
- Change: for a site whose callee `deallocates` and whose pointee is array-allocated, register ONE `Acc::Atom` with
  `k.place = place_now(ptr)`, `k.count = len(block_of(ptr))`, `k.owns = true`, `k.field = elem_fkey(pointee)`, `k.text`
  as for a cell. The shape is the array-part atom beside it (16800-16828: `k.place = al.first; k.count = int_lit(...);
  k.field = elem_fkey(al.element)`), and `Acc::Atom::count` is documented "a range atom: the place is the range's first element
  and `count` its length" (13017-13019). The pairing function reads `count` for the range test (`in_range`, 5862). The
  builder must confirm that `count` may be a non-literal `E` there (it is for `owns_range(p, n)` atoms of callees, which pass
  `lower(*e.b ...)`); if the pairing needs a variable base, bind `ptr` to a temp first (the sink pattern at 9357-9378). The
  offset: an interior `ptr` fails the offset row first (`invalid-free`) so its range is irrelevant, but use `loc(block_of(ptr), 0)`
  as the place if the pairing needs a block start (check at the first run).
  The liveness cell registration (16898-16910, `block_consumes`) is unchanged.
- Loud first: step A raises `internal_error` at 16867 when `array_alloc(pointee)` for a `deallocates` callee (the existing
  branch for array parts at 16872-16895 shows the shape).
- Tests: must-fail `unsequenced`: `return p[1] + (free(p), 0);` in the shape of `tests/memory/negative/free_arg_unsequenced.c`
  (expect `unsequenced`); must-verify the sequenced twin.

### T3, T4: encoder side only (cache key; the count threaded). My side: section 1, item 5.

### T5 (UNSOUND if missed): `loop_token_exemption`'s terms have no offset conjunct; every owner update goes through the value rows
- Site: `loop_token_exemption` 26795-26846: per owner `carrier_guard && t == tok_slot(p)` (26807), per written site `on && t ==
  tok_slot(ptr)` (26830), per heap place `gt && kt > none && t == tok_slot(lroot)` (26836-26841). None has `offset_of == 0`.
- Today: an interior pointer in an owner names the same block, so the term exempts the SAME token the invariant carries
  (`acc(tok_slot(p), "tok")`, 27966, under the same guard), never another. Record 0065 item 18 already says this and that the
  value rows (`offset_of(nv) == 0 && perm(tok_slot(nv)) == write`: 5314-5318, 5415-5419, 5598-5602) are what keeps interior
  pointers out. With n slots an interior pointer `p + 1` is a valid, readable pointer, so the question is whether any path
  can store it into an owner without a value row. Answer in section 5: only the `int **` alias store into an owning member or
  global (already the known gap), and what that changes is stated there.
- Change: (a) the `len == 1` conjunct is added to the three value rows in an array-allocated unit (so an owner can NEVER hold an
  n-slot block, which is what makes every owner carrier's `block_lens` (27998, 27324) true by construction and what keeps
  `loop_token_exemption`'s owner term sound: the carried cells are slot 0 of a one-slot block). (b) The exemption terms for
  heap PLACES (26836) already carry the token the place's own `acc` carries: unchanged for the new range place, which is a
  `cell_less` place (section 4) that keeps `kt`, `gt`, `lroot` exactly as the struct-with-array case does (22470-22660). (c) Add
  no offset conjunct to the exemption terms (it would only drop an exemption and produce false `leak`s; record 0065 item 18's
  "stay as they are").
- Loud first: step A makes each of the three value rows `internal_error` for an array-allocated pointee (a user row replaces it
  in step B). This is unreachable from C until the encoder opens, so the VIR self-test case "a counted view's result stored into
  an owning local" is the evidence.
- Tests: must-fail `owning int *v = malloc(n * sizeof(int))` (expect `permission`, the owning-local row's new text) with the
  must-verify twin `int *v = malloc(n * sizeof(int))` (a plain local); must-fail `owning int *v = p + 1` of a plain n-slot
  pointer (expect `permission`: the OFFSET conjunct, text "receives a pointer that is not the start of a block").

### T6: `tok_slot` ignores the offset
- Site: `tok_slot` 8788 (`loc(block_of(p), -1)`), used by every token row: 9061-9067, 9110, 9151, 24697-24757, 27282, ...
- Today: `free(&p[1])` passes the token row and fails the offset row (invalid-free "may not be the start of an allocation", 9156).
  Since the token row is block-level, an n-slot interior pointer behaves the same: the offset row is the one that catches it.
- Change: none to `tok_slot`. The rule "every new row that reads a token through a pointer has an offset row beside it" is
  met by: S2's rows keep the existing token row then the offset row in that order (9122-9156: they come BEFORE the new
  length-generic rows, so an interior pointer fails once, at the offset row); S5's `len == 1` row is placed AFTER the existing
  `offset == 0 && perm(tok) == write` row, never before; the range place's guard (section 4) includes the token guard `gt`
  and its entry row is preceded by the existing token place's row.
- Test: must-fail `free(p + 1)` of an n-slot block (expect `invalid-free`, "frees `p`, which may not be the start of an allocation").
  `tests/memory/negative/ptr_arith_call_interior_wrong.c` is the one-object precedent for an interior pointer to a call.

### T7: `flag_follows` matches cells by member path only
- Site: `flag_follows` 28045-28100, matching test at 28077-28080: `c.path == pl.mpath && cell_suffix(c.type) == pl.suffix &&
  c.type == pl.type`; premise at 28083-28093 already has `offset_of(pl.lroot) == 0` and `block_of(owner) == block_of(pl.lroot)`.
- Today/with n slots: it relates the OWNER's one cell to the place's one cell (slot 0). An owner holds only `len == 1`
  blocks (S5), so `block_of(owner) == block_of(lroot)` forces `len == 1` and the one place cell is the owner's cell. For the
  new range place there is no `Place::kd/ds` cell snapshot to match (`pl.value` is false for a `cell_less` place; the first
  line of `flag_follows` already returns `nullptr` for `!pl.value || pl.kd.empty()`, 28048-28051).
- Change: nothing for the new range place (it returns `nullptr` by its first test, because the range place is `cell_less`). For
  a ONE-CELL heap place of an array-allocated pointee (a holder that still has a cell place) add
  `if (array_alloc(*pl.type...)) return nullptr;` as the first line of `flag_follows`. Consequence: a conjunct
  of the loop invariant is dropped, so at worst a FALSE ALARM (the `flags_kept` owner carrier loses a fact); it cannot
  prove anything extra. The back-edge check 28291-28300 uses the same function, so entry and back edge stay in step.
- Test: a must-verify loop that uses an owner of `int` and an n-slot plain local in the same unit (it verifies only if the
  loss of the conjunct costs nothing in that program); if it false-alarms, the test is the `expect` of the reported row
  and the orchestrator decides (report as UNCLEAR, never drop the row).

### Trap 8: the `internal` rows a wrong program can then reach
1. `block_rows` "the lengths of a block", 9161 (`add("internal", block_lens(p, t), "the lengths of a block")`). An n-slot block
   passed to an UNcounted `owns_block` callee (`requires owns_block(p)`), or returned under an uncounted `ensures
   owns_block(result)`: today `internal` (an exit 3), so it fails closed. Change: for `!dealloc` and `array_alloc(t)`, the same
   condition `len(block_of(p)) == 1` is added with category `permission` (not `internal`) and the message item 17 gives: at a
   call, "calls `g`, which needs ... passes `p`, which may be an array of objects, where one object is owned"; at a return the
   record gives no text (QUESTION 2). Placed after the liveness rows, before the cell rows (so slot 0's row never speaks first).
   Test (must-fail): `g(p)` with `g(int *q) requires(owns_block(q))` and `p` from `malloc(n * sizeof(int))`, expect
   `permission`; must-verify twin with `malloc(sizeof(int))`.
2. Owner carriers' `len == 1`: `owner_invariants` 27996-27998 and `wblock_invariants` 27324, both automatic invariants
   (`auto_invariant`). The value rows (S5) make them true for owners. For a WRITTEN site (`cerastes_loop_invariant(owns_block(p))`
   of an n-slot `p`), nothing today asserts `len == 1` at the loop entry before Silicon checks the automatic invariant:
   `wblock_rows` 27387 asserts cells, not lens. What Silicon reports for a failed automatic invariant I did NOT read
   (UNCLEAR; the likely category is `internal`, i.e. fail closed with an exit 3, but not proven). Change: in `wblock_rows`
   (entry, and its back-edge twin) add, for an array-allocated pointee, a `permission` row `len == 1` under the site's guard,
   "this loop's invariant takes `p` as one object, but it may be an array". Test (must-fail): a loop with `cerastes_loop_invariant(
   cerastes_owns_block(p))` over an n-slot `p`, expect `permission`.
3. The heap-only `WF` conjunct (the plan's item 9 of Part A; `loop_places`' neighbour at about 24330, "a pointer variable the
   loop assigns and that is declared outside it stays well-formed", comment at 24326): NO change planned; it rests on "a pointer is
   formed after its bound row" and `len` is symbolic but the bound rows read `len(block_of(.))` as they do today. One
   must-verify case with `p = p + 1` over an n-slot block in a loop pins it.
4. `block_pure`/`WF` of a counted view in `f__wf` (CMode::Wf): handled in section 1 (it states `len == n`, no cells).

## 4. The free rows and the loop place, as Viper text (form 1, "per type")

### Form 1 ("per type") vs form 2 ("uniform")
Form 1: only a pointee type the unit allocates as an array gets length-generic rows (items S1 to S8 above, all guarded by
`array_alloc(pointee)`), so every other program, and every other type of the same program, keeps its Viper byte for byte.
Form 2 ("uniform") would make EVERY heap program length-generic: `block_conj`, `block_rows` and the loop heap place would drop
`len == 1` and the one-cell rows for every pointee in every heap program unconditionally, which changes the emitted Viper of
every existing heap test (about 140 files under tests/memory with `malloc`/`free`; the regen diff would list all of them),
removes the "one object versus an array" distinction the user rows of S3 and S5 draw (an uncounted `owns_block(p)` could not
mean one object any more; `owning int *p = malloc(sizeof(int))` could not tell its block from an n-slot one without `owning(n)`),
and puts a quantifier into every free's contract and every heap place. S53 decides; I design form 1 below and only note that
form 2 is the same code with `array_alloc` replaced by `true`.

### The free call rows (S2). `block_rows` 9081, `dealloc == true`, `array_alloc(*pt.pointee)` (a scalar, so no struct leaves)
Kept, in order (text already emitted, e.g. regen/tests/memory/struct_array_heap_unit_loop.c.c23.vpr lines 63-68; the same text
with `p` = `v_p__0`): the WF row (`internal`), the token row (`invalid-free`, "frees `p`, which may already be freed or may not be an
allocation (a local, a global or a member)"), [vlibc rows: not for a counted type], the offset row (`invalid-free`, "frees `p`,
which may not be the start of an allocation"), the liveness equation (`internal`), the liveness permission (`invalid-free`,
"frees `p` while a pointer to it may still be in use elsewhere").
REPLACED: `assert (!(p == null)) ==> (len(block_of(p)) == 1)` (the `internal` row 9161) and `... ==> (!((perm(p.v_int) != write) ||
(perm(p.d_int) != write)))` (the `invalid-free` row of 9166), by, through the array-part sink `adda` (the sink is the one in
`block_call_rows`, 9357-9378; `block_rows` already takes it as `adda`):

```
if (!(p == null)) { t__a := p }
if (!(p == null)) { assert forall k: Int :: { loc(block_of(t__a), k) } (0 <= k && k < len(block_of(t__a))) ==> acc(loc(block_of(t__a), k).v_int) }   -- invalid-free, "frees `p` without owning all of it: `*p` is not owned here"
if (!(p == null)) { t__b := p }
if (!(p == null)) { assert forall k: Int :: { loc(block_of(t__b), k) } (0 <= k && k < len(block_of(t__b))) ==> acc(loc(block_of(t__b), k).d_int) }   -- same category and message
assert (!(p == null)) ==> (forall k: Int :: { loc(block_of(t__b), k) } (0 <= k && k < len(block_of(t__b))) ==> (loc(block_of(t__b), k).d_int ==> RANGE(loc(block_of(t__b), k).v_int)))   -- internal, "the range of the value under its flag"
```
(Shape of the sink's rows: lines 128-134 of regen/tests/memory/struct_array_heap_malloc.c.c23.vpr, `t__6 := loc(member(v_p__0, 0), 0)`,
`assert forall k: Int :: { loc(block_of(t__6), k) } ((offset_of(t__6) <= k) && (k < ...)) ==> acc(loc(block_of(t__6), k).v_int)`.)
The row category `invalid-free` and the message are the ones the one-cell `may_write` row has today (`part` is `*p`, `c.text`);
they are marked rows (`emit_marked_row`, 5780: `expected_reason = "insufficient.permission"`), which is how the sink makes them.
A new marked row changes no existing text because it is under `array_alloc`.
`mode` of the dealloc view is `Uninit` (the parameter is `ref_to_uninit`), so no flags row, as today.

### The free view's method contract (S1): `block_conj` with `deallocates` and `array_alloc`
`requires` text: as today (`...&& acc(lvloc(block_of(p_ptr)).lv)`) with the `len == 1` conjunct DELETED and the two `acc` conjuncts
(and the range line) replaced by the three quantified conjuncts of section 1's counted view, over `[0, len(block_of(p_ptr)))`.
Use `range_perm(p, int_lit("0"), dom("len", {block_of(p)}), "v_" + sfx)`. NOT `offset_of(p)` as the lower bound: the offset
conjunct `offset_of(p) == 0` stands before them.

### The loop place (S7, item 19): a pointer local of an array-allocated pointee holding an n-slot block
Precedent to reuse, and why it fits: `HeapArr` (25681-25696) is "the array part of a heap place's block as a place of the
loop": `hb` (entry base), `bound` (a local assigned the first slot, "the trigger of Silicon's quantified permissions is a
variable"), `kv`/`kd` (the permission of the first slot at entry, all slots of a held block hold one amount), `guard`, `reach`,
and the three row builders use a LITERAL count only at three lines:
24847 (entry rows), 24970 (invariants), 25371 (back edge), each `hi = offset_of(bound) + int_lit(h.count)`.
Plan:
1. `HeapArr` gains `E count_e` (null: today's literal `count`) and `bool whole {false}` (the n-slot place). A helper
   `heap_range(const HeapArr&)` returns `(lo, hi)`: `(offset_of(bound), offset_of(bound) + int_lit(count))` for today's, and
   `(int_lit("0"), len(block_of(bound)))` for `whole`. The three sites call it. Nothing else of the invariant text changes: the
   permissions at the entry amounts, the flags kept (`... && old(flag, lh_N) ==> flag`), the range under the flag, the values kept
   where `kv` is held and no write reaches (24964-25000 quoted).
2. In `loop_places` (heap section 22367): for a pointer local `v` (not address-taken, not owning) whose pointee is
   array-allocated, skip the one-cell `Place` loop (`for ci ... cells`, 22470-22560: `cells` cleared, `cell_less = true`, the
   existing `cell_less_cell {hb, pt, ...}` at 22466 gives the token-and-liveness-only place) and push ONE `HeapArr` with
   `hb = hb`, `bound` a fresh local (`assign(heap_entry_, bt, hb)`, as 22289 does for a part's first slot), `count_e = null`,
   `whole = true`, `element = pt`, `sfx = use_cell_type(pt)`, `cmp = cell_suffix(pt)`, `text = "*" + v.name`.
   The Place keeps `kt`, `gt`, `olinks`, `ktv` (token and liveness), so `loop_token_exemption` (26836-26841) is unchanged.
3. THE GUARD (the point to get right). `ha.guard` must be `gnull && <the token place's guard gt> &&
   block_of(bound) != block_of(every other HeapArr and every owner carrying a block of that type)` (the last two as 22596-22600
   and 24155-24160 do). Reason: the function holds a heap block's token and, in a heap program, every pointer local of `int`
   in the unit now takes this place, including a pointer that points into a stack array, a global array or a range parameter
   (`int *q = a;` with `requires owns_range(a, n)`), whose block has no token and whose slots are already another place's
   (`ArrayPlace`, `RangePlace`): a place without the token guard would hold the same slots twice (two full `acc`s = `false` in
   Viper = vacuity). With the token guard those pointers' range place is off and they behave as today (framed by the array
   or range place's own hit tests, 21200+). Test for this: a loop over `int *q = a` (parameter range) in a unit that also
   allocates an array of int: must-verify (the place is off for `q`), and its must-fail twin (an out-of-range write).
4. Entry row text (24843-24856 shape, `kv`/`kd` taken at entry):
```
if (guard) { assert forall k: Int :: { loc(block_of(bound), k) } (0 <= k && k < len(block_of(bound))) ==> acc(loc(block_of(bound), k).v_int, kv) }   -- permission, "this loop begins without the permission to `*p`"
if (guard) { assert forall ... acc(... .d_int, kd) }                                                                                              -- same
```
   invariants: `guard ==> (forall k :: ... acc(.v_int, kv))`, `... d_int, kd`, flags kept, range under the flag, values kept; back
   edge: the same two marked rows with "an iteration of this loop ends without the permission to `*p` that it began with".
5. Holders (22399-22405 `HeapHolder`, consumers 24181-24330): a holder that is an UNUSED pointer local of an array-allocated
   pointee must put `(ref, suffix)` in `HeapHolder::arrs` (as `holder_arrays` 25663-25677 does for a structure's array parts) so
   the range place is case-split against its block (`case_split(block_of(h.bound) == block_of(holder.ref))`, the pattern at
   23085-23094). UNCLEAR whether more than that is needed; the first loop test decides (a Silicon `insufficient.permission` of
   its own on a correct program = a missing split).
6. Reads in invariants (`cerastes_forall ... p[k]`): `wb_ctx_.harrs` is already consulted for the framing hit tests
   (23085-23094, 27093-27100, 27637-27645); the hit test for a `whole` place is `block_of(q) == block_of(bound)`-based
   and must not use the literal count (check `27093-27110` and `27637-27660`: they read `h.bound`/`h.cmp`, not `h.count`;
   grep showed `h.count` only at 24847, 24970, 25371).

Interplay with the owner invariants: an OWNER (`owning int *v`) never holds an n-slot block (S5), so it stays the one-cell
carrier and `owner_bg` (22570-22600) makes the range place and the owner's block disjoint exactly as for one-object places.

## 5. Item 18: write paths to an owner, and what an n-slot block changes

Every row below is the same conjunct, `nv != null ==> offset_of(nv) == 0 && perm(tok_slot(nv)) == write`, `permission`.
An interior pointer of an n-slot block (`p + 1`, `&p[1]`: `offset_of == 1`) is therefore REPORTED at every path that reaches
one, the same as an interior pointer of a one-object block today. The new conjunct `len(block_of(nv)) == 1` (user row, text
item 17: "owning `v` receives the start of an array; write owning(n)", QUESTION 3 on `owning(n)`, which is M8) is added after it.

| write path | function where it reaches a value row (line) | interior `p + 1` reported? |
|---|---|---|
| initializer `owning int *v = e;` | `owning_write(const Stmt&)` 5552 from the `Decl` handler 18450 -> `owning_rows` 5570 (offset conjunct at 5600-5606) | yes (`permission`) |
| assignment `v = e;` | the same, `kind == Assign` (reassignment: the ending row too) | yes |
| compound `v += 1`, `v++`, `v--` | lowered by the encoder as an `Assign`/`AssignE` of `v` with an `ElemAddr` value (record 0065 item 6): same paths. I READ no VIR for the encoder's lowering of `v++` (the edg note says); if it makes the update a different node, that node needs a case | yes if it is an Assign/AssignE; UNCLEAR for any other node |
| store through the owner's cell (`v` address-taken: `*(&v) = e` and a write of the cell) | `write_cell` 6925 -> `owning_write` 6936; through an alias `*pp = e` with `pp == &v`: `owner_alias_rows` 4578 -> `owning_rows` (4592) | yes |
| assignment inside an expression `(v = e)` | `AssignE` handler: `owning_rows` at 14219; owning global 14204 and 14212 `global_owner_rows`; member 14228 `leaf_value_rule` + `owner_alias_rows` 14230 | yes |
| owning GLOBAL or `static` local, statement store | `global_owner_rows` 5293 (offset conjunct 5316-5322) called at 7790 and 7799 | yes |
| owning MEMBER, statement store `s.q = e;` `p->q = e;` | `leaf_value_rule` 5405 (5418-5424) called at 7808, with `owner_alias_rows` 7813 | yes |
| call result `v = f(...)` | the call is a value; the store is the Assign above | yes (the callee's own ensures decides the block; an n-slot block comes only from the counted view) |
| structure copy / aggregate store of a struct with owning members (`t = s`) | 7398-7399 and 14038-14039: per owning leaf `global_owner_rows` or `leaf_value_rule` | yes |
| owner update deferred inside a full expression (sequencing) | the effect is replayed through `owning_write` at 17883 | yes |
| `realloc` | M8 (not built) | n/a |

**The `int **` alias store into an owning MEMBER or GLOBAL (`*pp = p + 1` with `pp == &s.q`, `&g`)**: still reaches NO value
row (record 0065 item 18, "As built after session 1"; I confirmed in the table: `owner_alias_rows` 4578-4595 loops only over
`owners_in_scope()` whose `o->address_taken`, i.e. owning LOCALS; there is no member/global counterpart, and the `Store`/`StoreE`
paths at 7790-7813 and 14204-14230 recognize a member or global owner only by a `MemberAddr`/`GlobalAddr` address). What an
n-slot block changes:
- (i) the stored value can now be the START of an n-slot block (`*pp = p`, offset 0): the owner then holds a block whose `len` is
  not 1 with no row refusing it. Consumers: `free(s.q)` is length-generic and CORRECT (it frees all slots, S2); the end-of-scope
  and `main` leak rows are token-based (one token per block: unchanged); a hand-back through an uncounted `owns_block` callee,
  return, or `ensures owns_block(s.q)` meets S3's user `len == 1` row (`permission`); a LOOP that carries the owner (`owner_invariants`
  27998: `block_lens` as an automatic invariant, and its entry rows 28102) meets S6's user row. So it is reported at the consumer,
  as the interior value already is.
- (ii) the stored value can be INTERIOR (`*pp = p + 1`): every consumer reports it exactly as record 0065 item 18 lists
  (hand-back, `owns_block` callee, `free` offset row, leak). The n-slot-specific difference is that `p + 1` is now
  DEREFERENCEABLE (`offset 1 < len`), so a read of `s.q[0]` through the held ghosts is not the one-past pointer it was; the
  permission to slot 1 is held by the function's own `p`, not by `s.q`'s carrier, so the owner carriers (which carry slot 0 at
  `offset_of(v)`, 27971, `block_cells(p, ...)` = the cell AT `p`) would, if the owner ever held `p + 1`, name the cell at slot 1.
  This is reachable only through the alias gap. I could not prove it reports in every loop shape; item 18's argument (a
  loop-carried term carries a token and never drops one, 27966 and 26807) still holds because the terms name `tok_slot(p)`,
  which is block-level. RISK 1 below: add a must-fail test per consumer for the alias path with an n-slot block, and treat any
  that verifies as a stop.
- (iii) the stale held ghost only adds false alarms (a correct free-then-`malloc` through the alias is reported): unchanged.

## 6. Every way an n-slot block can leave the function

| exit | today (read) | after H1 | verifies? |
|---|---|---|---|
| argument to an UNcounted `owns_block` callee (`requires owns_block(q)`), given or borrowed | `block_call_rows` 9249 -> `block_rows` 9081: `internal` row 9161 (exit 3) | user row: `permission` `len == 1` ("passes `p`, which may be an array of objects, where one object is owned") | no |
| argument to a callee with `requires owns_range(q, n)` (a borrow or a consume of the elements) | the range rows of record 0060 (`permission`) over the quantified permissions; a consume leaves the token held: the caller's `free` row 'frees `p` without owning all of it' (`invalid-free`) or the leak row | unchanged; this is a legitimate borrow (the S3 merge sort's second parameter): NOT H1's "passing the block to a callee", which means the whole block with its token | borrow verifies; whole-block hand-off does not |
| `return p;` with `ensures owns_block(result)` (uncounted) | `block_rows` at_return: `internal` lens row | user row `permission` (wording: QUESTION 2) | no |
| `return p;` with no block atom in the `ensures` | the token is held at `l_end`: `assert forperm t: Ref [t.tok] :: false` (`leak`) | unchanged | no |
| store into an owning local/member/global | the three value rows | + `len == 1` user row | no |
| store into a plain (non-owning) pointer local, member, global | no row (a copy): the token stays with the original local; at its end `leak` | unchanged | no (leak) |
| `ensures owns_block(p)` for a PARAMETER `p` that is the n-slot block (the function borrows nothing: it allocated it) | at the return: `block_rows` at_return | user row | no |
| `ensures owns_range(a, n)` of a malloc'd local | the range rows give the elements back, no token: leak | unchanged | no |
| `free(p)` | S1/S2 | consumes all `len` slots | verifies when held whole |
| `realloc`, `owning(n)`, `owns_block(p, n)` of a user callee | not built; the encoder refuses (item 1 amendment) | counted atom outside a view: `check_program` error | n/a |

## 7. VIR self-test cases for the lowering step (src/viper/selftest_cases46.inc; the helpers are in selftest_cases17.inc)

`heap_alloc_view` (selftest_cases17.inc:15) and `heap_free_view` (:57-75) build the one-object views; add
`heap_alloc_counted_view(k, name, pointee)` (a `Function` with a parameter `n`, `req(0 <= n)`, `trusted`, `result_init`, and
`k.b.counted_block_atom(k.R(f), k.F(f, 0), k.at())` under `r == NULL || ...`). Cases use `lc(name, doc, build)` (verify or
`k.fail(category, loc)`), `rc/rl/ru/rh` for rejections (selftest.cpp:574-640). Each pins:

1. `h1_counted_view_roundtrip` (verify): `p = malloc_n(n)` with `1 <= n`, write `p[0]`, `p[n-1]`, read both, `free(p)`. Pins the
   counted view text, S2's rows, the quantified free contract.
2. `h1_index_at_n` (fail `out-of-bounds`): `p[n] = 0`. Pins `len == n` (a view with `len == 1` or no length fails differently).
3. `h1_read_before_write` (fail `uninitialized`): `int x = p[1];` before any write. Pins `Uninit` mode for the counted result.
4. `h1_free_then_write` (fail `permission`): `free(p); p[1] = 0`. Pins T1 (all slots consumed).
5. `h1_free_interior` (fail `invalid-free`): `free(p + 1)`. Pins T6 (offset row, before the range rows).
6. `h1_leak` (fail `leak`): no free. `h1_double_free` (fail `invalid-free`): `free(p); free(p)`.
7. `h1_zero_count` (verify): `malloc_n(0)` then `free`. Pins `len == 0` and the empty quantifiers (and that the token is granted).
8. `h1_free_partial_range` (fail `invalid-free`): a callee consumes `owns_range(p, 2)`, then `free(p)`. Pins "without owning all of it".
9. `h1_unsequenced_free` (fail `unsequenced`): `p[1] + (free(p), 0)`. Pins T2's range access.
10. `h1_owner_receives_array` (fail `permission`): `owning` local `= malloc_n(n)`. Pins S5's user row; its twin stores a one-object
    `malloc_one()` (verify: the `len == 1` conjunct is provable).
11. `h1_owner_interior` (fail `permission`): `owning v = p + 1`. Pins the offset conjunct for an n-slot block.
12. `h1_uncounted_callee_array` (fail `permission`): `g(p)` with `g` requiring `owns_block(q)`; twin with the one-object `p`.
13. `h1_one_object_beside_array` (verify): ONE unit with both `malloc_one()` of int and `malloc_n` of int: the one-object
    `free` verifies under the generic free rows (len 1 from the uncounted view). Pins "uncounted stays one object".
14. `h1_other_type_unchanged` (verify; plus a TEXT check `k.text_checks`, as at selftest_cases45.inc's end): a unit with `malloc_n` of
    `int` and a one-object `free` of `char`/`long`: the `long` free's text still contains `len(block_of(p)) == 1`. Pins form 1.
15. `h1_loop_fill_and_sum` (verify) and `h1_loop_write_past` (fail `out-of-bounds`): `for (i = 0; i < n; i++) p[i] = i;` then a
    sum loop, then `free(p)`. Pins the range place (S7: entry rows, invariants, back edge) and its twin.
16. `h1_loop_over_range_param` (verify): in the same unit, `int *q = a` with `requires owns_range(a, n)` looped over. Pins the
    token guard (4.3).
17. `h1_loud_*` (`ru`/`rh`, `must_contain` "record 0065"): one per step-A guard (free rows, sequencing, each owner row, the loop
    place, a counted atom on a body-ful function, a counted atom on a struct pointee, `Allocator::Vlibc`) while the rows are untaught;
    each is deleted when the guard is replaced by its rows.
18. `h1_counted_view_check` (`rc`, `check_program`): `b` on an `OwnsBlock` outside an allocation view; a non-`Formal` count; `b` on a
    `requires` atom.
19. `h1_long_and_long_long` (verify): `malloc_n` of `long` and a one-object free of `long long`: one VIR type, so one key, the
    generic rows for both. Pins record 0032's sharing.

Each new case raises the case count; `scripts/check.sh` has `VIR_CASES_MIN=4111` (line 107) and `scripts/test_run_tests.py` 3491
pins the same: the orchestrator moves the floor.

## 8. Risks and questions (fail closed or unsound stated first)

- **R1 (UNSOUND if wrong, a stop):** the `int **` alias store gap (section 5). It reaches no value row; what an n-slot block
  changes is stated; none of it is tested yet. I would add one must-fail test per consumer (hand-back, `owns_block` callee, free,
  end of scope) with an n-slot block stored through `*pp = p`, and I would treat a verified one as a stop. Fail closed per
  consumer is my reading; unproven.
- **R2 (UNSOUND if the guard is wrong):** the range place's token guard (4.3). Without it a pointer into an array or a range
  parameter takes a second place over slots another place holds (two full `acc`s in an invariant). I believe the guard is
  right because only a heap block's token is held; UNCLEAR whether `gt` is the right ghost (it is the token place's guard, 22470-22560,
  which I read only partly) or whether a fresh `perm(tok_slot(bound)) > none` snapshot is needed.
- **R3 (fail closed):** an automatic invariant's failure (`block_lens` at 27324, 27998) maps to something I did not read. Section
  3, trap 8.2 adds the user row so the unmapped failure never occurs; if the row is forgotten the outcome is Silicon's own error.
- **R4 (the record disagrees with the code):** record 0065 item 17 says "the rows that state `len == 1` for it are user rows ... at
  a call or a return". The code states `len == 1` at three more places that item 17 does not name: the two automatic invariants
  (27324, 27998) and the owner entry; they need the same treatment (S5, S6). Also item 16's `requires 0 <= n` against "no
  `0 <= n` row is added" (the row exists as an ordinary precondition obligation of the call; it is provable after the
  conversion row; make sure the encoder's `n` argument is the value AFTER the conversion row, or the precondition row fires
  first with category `precondition`, not `conversion`: encoder note).
- **Q1 (choose a rule the record does not state), fail closed:** the wording and category of the return-side user row
  (S3 at a return): "returns `p`, which may be an array of objects, where its contract promises one object" (`permission`). I
  would use it.
- **Q2 (fail closed):** the wording of S5/S6's rows says "write owning(n)", a form that is M8 and not accepted. I would say
  "an owner holds one object; an array's owner is M8 (decision 0065 item 21)" and let the orchestrator choose.
- **Q3 (fail closed):** `flag_follows` returns `nullptr` for an array-allocated pointee (T7): it drops an invariant conjunct, so a
  correct program with an owner and an n-slot place in one loop may be reported. The record (item 18/T7) says "match the
  slot"; I chose "turn it off" because no n-slot block can reach an owner. If a consumer program needs the conjunct, the
  orchestrator decides.
- **Q4 (the lint, not mine):** `scripts/lint_viper.py` `view_problem` pins the view header (parameterless), four lines, the
  prefix ending `len(block_of(res)) == 1`; a counted view has a parameter, a `requires`, and a quantified tail. The lint-owner
  must admit it and the free view's quantified `requires` before the first emit reaches the lint step.
- **Q5 (scope):** I assumed `T` may be `bool` and any enum (the encoder's filter says: not char, not pointer, not struct). The
  key (`IntType*`/bool flag) works for both. If the encoder allows only integers, drop the bool flag.
- NOT READ / not done: the owner entry rows `owner_rows` (28102-28290) beyond their first lines; `register_access`'s pairing code for
  a non-literal `count` (T2's confirmation); the full `loop_places` heap section 22470-22660 (place construction) and
  24181-24330 (holders' consumers); how `lint_viper.py` pins the free view. Each is named where it matters; the builder reads it.
