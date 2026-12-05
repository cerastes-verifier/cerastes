# M4.5f1 planning survey: silent traps for predicate instances (2026-12-05)

A read-only survey by an Explore or Plan agent of the planning session of M4.5f1, saved verbatim (the agent's final report). Claims tagged [read] were read by the agent at the cited lines; [inferred] ones were not run.
The plan cites this file's sections 1 to 8 as "the traps". Its line numbers are `main`'s at `7024e016`.

# Silent traps for predicate instances (M4.5f1): survey of encode.cpp, check.cpp, lower.cpp and vir.*

I only read files and ran read-only git commands. Each claim is tagged [read] (I read the lines) or [inferred], with path:line. All paths are under `/home/mborland/Documents/cerastes/cerastes/`.

## 1. The leak check
- **Function end.** `leak_row` is at `src/vir/lower.cpp:20728-20739` and is called once after the end label (`:29741`) [read]. It is skipped when `!heap_ || f.noreturn` [read].
  - The exemption comes from `leak_exemption` (`:20664-20726`). For each `ensures` site in `blocks_of(f)` (OwnsBlock sites only, `:8466-8485`) it adds the term `g && offset_of(q)==0 && t == loc(block_of(q),-1)`. `main` also gets the `held_g` terms of owning globals and `exempt_owned_fields` (`:20691-20723`). With no sites the body is `false` [read].
  - The printer is `src/viper/emit.cpp:154` [read]. Kept emitted file `scripts/testdata/part_d/heap_owns_block_contract.vpr:95` [read]:
    `assert forperm t: Ref [t.tok] :: (offset_of(p_p__0) == 0) && (t == loc(block_of(p_p__0), (-1)))`
    A function that hands nothing back gets `... :: false` (`:197`).
- **Loop back edges.** The row is at `lower.cpp:25841-25851` and exists only `if (heap_ && (loop_may_allocate(s) || !wbs.empty()))` [read].
  - `loop_may_allocate` (`:27112-27127`) is true only when some callee has an `ensures` OwnsBlock site [read].
  - The exemption is `loop_token_exemption` (`:27129-27178`): owners, written `owns_block` sites, and heap places with `kt > none` [read].
- **`heap_`** comes from `is_heap_program` (`:896`, `:8585-8619`). It looks at owning members, globals and locals, and at contract and loop OwnsBlock sites only [read]. `field tok` is declared only in a heap program (`src/viper/prelude.cpp:198`) [read].
- **Traps:**
  - (a) `forperm` sees only top-level chunks (record 0028, lines 206-208 [read]). A token folded inside `P_cell(c)` is invisible to it, so a function that ends holding a folded instance it does not return passes silently. This needs a second `forperm` over the predicate, with its exemption taken from the predicate atoms of the `ensures` [inferred].
  - (b) A loop body that unfolds `cell(c)` and does not fold it back has its block dropped by the invariant's exhale. No row fires unless `loop_may_allocate` or `wbs` holds [inferred from `:25841`]. Unfold statements and callees whose `ensures` holds a predicate instance must count there.
  - (c) If a unit's only `owns_block` is inside a predicate body, `heap_` is false: there are no leak rows anywhere and no `tok` field [inferred].

## 2. Contract atoms
- **Kinds** (`src/vir/vir.h:415-423`) [read]: Owns 417, Reads 418, Live 419, OwnsBlock 420, OwnsRange 421, ReadsRange 422. `is_range_atom` is at `:426`.
  - The Atom node is `vir.h:507`. Its fields are `atom` (`:632`), `amount` (`:633`), `implicit_atom` (`:640`) and `vlibc_block` (`:643`).
  - The operands are `a`, `b`, `c` only. There is no argument list, and `PlaceKey` (`:1347`) has a single root.
- **Collection.** `AtomCollector` (`src/vir/vir.cpp:1870-1933`) collects only `Expr::Kind::Atom` through `&&`, guarded `||` and `?:`; its `default: break` is at `:1923` [read].
  - `collect_contract_atoms` (`:2256-2276`) splits on `== OwnsBlock`. Every other kind becomes a "permission atom" with a ghost amount (`requires_atom_count`, `:2481`) [read].
- **Ghost amounts and partners.**
  - The encoder's `finish_atoms` (`src/backend/encode.cpp:16969`) numbers the `requires` atoms (`:17094-17124`) [read].
  - An `ensures` atom's partner is a `requires` atom of the same kind with equal `atom_place` (`:17240-17248`). An atom with no partner gets an output amount (`:17294`) [read].
  - VIR: `atom_partners` (`vir.cpp:2163`) and `atom_place` (`:2119`) [read].
  - Lowering: `atoms_of` (`lower.cpp:8416`) supplies the Perm formals and outputs (`:29438-29451`). `atom()` (`:11101`) dispatches block, then range, then cell [read].
  - `push_clauses` (`:29276-29290`) only splits the clause when it holds a range atom or a quantifier [read].
- **Where a new kind must be added:** `vir.h:415`, `vir.cpp:978`, `:1057`, `:2119`, `:2163`, `:2270`, `:2442`.
- **Switches over AtomKind:** there are only four, and none has a `default:` (`vir.cpp:978`, `vir.cpp:1057`, `lower.cpp:15698`, `encode.cpp:17020`) [read]. The build uses `-Wall -Wextra -Werror` (`CMakeLists.txt:29`) [read], so a new enumerator fails the build at those four [inferred].
- **The silent traps are boolean tests on the kind:**
  - `site_takes_cell` (`lower.cpp:10562-10565`) is `!= Live && !range` [read]. A new kind therefore becomes a cell site whose cells are the pointee's leaves (`site_cells`, `:9920`). It then:
    - frames contract reads (`:12941`) and applications (`apply_frame`, `:30038`);
    - feeds `memory_fields` (`:13477`) and the loop's `held_keys` (`:22158`).
  - Code of the form `owns = (kind == Owns)` falls through to the "reads" handling: `:16959`, `:17038`, `:19974-19980` (the return message even falls to the `live` text), `:20137`, `:21588` [read].
  - `writes_in_expr` (`:21848`) skips any kind that is not Owns or OwnsRange [read].
  - The checker validates every non-OwnsBlock kind as a place atom (`check.cpp:4595-4599`) [read].
  - A two-argument predicate (`lseg(a,b)`) would partner with, or be called a duplicate of, `lseg(a,c)` because the place key ignores the second argument (`encode.cpp:17114`, `:17243`) [inferred].
  - If the instance is an `Apply` node instead: it is never collected, so it has no site and no amount. `reads_heap` (`vir.cpp:1941`) and `expr_touches` (`lower.cpp:21090`) return true. It lowers through `apply_node` (`:14720`) as a function application, not as `acc(P(..))` [read/inferred].

## 3. Calls
- **0028 item 13's refusal for predicates is not implemented anywhere.**
  - In encode.cpp, `unsequenced_calls` is reported only for initializer lists (`:3599`, `:3807`, `:3986`, `:4111`, `:19423`) [read].
  - Lowering's `rejections_` (`lower.cpp:17832`, `:17849`) are 0021's chain rule, not this rule [read].
- **When a call counts as a memory access.** Only `if (track_mem() && (!mfields.empty() || ends_lifetime))` (`:16903`). `mfields = memory_fields(callee)` (`:16608`, `:13446-13535`) is built from the `requires` cell, range and block sites [read].
  - A callee that holds only `cell(c)` makes no access record, no tags, no `unsequenced` rows and no rejection.
  - So `inc(c) + get(c)` is checked in lowering's order only, which breaks 0028's "one verdict for every order" [inferred].
- **Frame at a call.** Explicit rows come first: `call_atoms` (`:15502`: the permission, flag and liveness rows, and amounts `min(perm)/(n+1)`) and `block_call_rows` (`:9488`) [read]. Then Viper exhales the precondition and inhales the postcondition.
  - Afterwards `held_updates` (`:4320-4360`) sets `held_v := held_v && holds_token(v)`, which reads only the top-level token [read].
  - A predicate instance gets no explicit row, so Silicon's own `call.precondition` is the first failure, which is exit 3 (loud). The amount minimum ignores `perm(P(c))` [inferred].

## 4. Loops
- **What is enumerated.** `loop_places` (`:22209`) takes the keys from `held_keys` (`:22151`: the `requires` sites, `requires` block sites reached through loads, and `main`'s globals). It adds the cells, and, when `heap_`, the heap places of pointer locals with `kv/kd/kl/kt` snapshots (`:22624-22720`) [read]. Ranges (`:21557`), owners (`:26145`), written atoms (`:2675`) and written blocks (`:2730`) are separate lists [read].
- **An atom in an invariant lowers to `true`** in `CMode::Inv` (`:14724-14731`) [read]. An unrecognised predicate atom in a user invariant is therefore silently `true`.
- **`stmt_touches` and `writes_in`.** Both default to looking at `s->expr` (`:21185`, `:21982`) [read]. A new Fold/Unfold statement must carry the instance in `expr`, or the loop may be judged memory-free.
- **Writes by callees.** `writes_in_expr` (`:21844-21888`) never counts a callee that takes a predicate as a writer [read]. That gives false alarms at the asserted back-edge rows (`:25779`), not unsoundness [inferred].
- **A resource the enumeration does not know** stays framed outside the loop: it is available after the loop but not in the body, so a use in the body fails loudly [inferred]. One that is created or unfolded in the body is dropped silently (see 1(b)).
- `array_block_possible` (`:26037-26096`) ignores predicate bodies [read].

## 5. `f__wf`
- **What it emits.** `wf_method` (`:31281`) writes: partner rows for `ensures` atoms with `amount < nreq` (`:31322-31345`) and for block sites (`:31347-31367`); bodiless ties (`:31369`); `not_invalidating` rows (`:31456-31505`); and the pure body as one more clause (`:31526`) [read].
- **How atoms and reads become ghosts.**
  - In Wf mode `atom()` gives `root != null && WF && in_block`, with distinctness facts for Owns only (`:11144`) [read].
  - Reads become ghost values framed by the sites' fields (`:12785-12965`) [read].
  - Applications become `hva_` ghosts (`:30244`).
  - The keep fact (`wf_keep_facts`, `:30981`) uses only `Reads`/`ReadsRange` holders with empty path and via (`:31013-31018`) [read].
- **What an atom of an unknown kind would do.**
  - As a cell site it frames reads of `c->x` in `f__wf`, which passes. The method itself reads `c.v_int` while the instance is still folded, so Silicon reports not.wellformed and the run exits 3 [inferred].
  - The keep fact skips it (safe).
  - `use_cell_type` on a struct pointee is an internal error (`:3593-3598`), so that path is loud [read].

## 6. Trusted, verified, and predicate declarations
- `verified()` is `!pure && body != nullptr` (`vir.h:1004-1007`), and a null body means "trusted" (`:975-985`) [read].
- **Sites that must learn a third kind**, so a predicate is neither verified nor trusted:
  - Lowering: `run()` (`lower.cpp:899`, `:937-948`, `:944`); `function()` (`:29398`), whose trusted branch is `:29540`; `compute_cycles` / `check_cycles` (`:2473`, `:2519`); `is_heap_program` (`:8604`); `array_block_possible` (`:26058`); the bodiless tests at `:11164`, `:11233`, `:22016`, `:31369`; the termination check at calls (`:16784`, `:16802`) [read].
  - Checker: `check.cpp:1365-1409`, `:1877`, `:2199`, `:2290`, `:2363`, `:6988` [read]; also `vir.cpp:550` [read].
  - Encoder: `encode.cpp:31733-31742` reads only `pure` functions that have a contract and skips predicates. Applications are built only for pure non-predicates (`:17877`); everything else is `call_in_annotation` (`:17881`) [read].
  - Output: `LExpr` has no predicate, fold or unfolding node (`lowered.h:79-99`) and the emitter has no predicate declaration [read].

## 7. `free`, scope exits, `return`
- **`free`.** A token inside a folded instance fails the free's token row (`token_held`, `:9242`): `invalid-free`, loud [read/inferred].
- **Scope exit.** `scope_exit` (`:6073-6152`) asserts write permission on each cell plus full liveness. A cell folded into a predicate gets a `lifetime` error, loud [read].
- **`return`.** `atom_returns` (`:19661`), `range_returns` (`:20361`) and `block_returns` (`:20831`) know no predicates. Silicon's postcondition check fails first, so exit 3 [inferred].
- **Owner ghosts (silent).** `held_updates` runs only after calls and frees, and a call only ever lowers `held_v` (`:26167`). After a call that takes and returns `cell(p)`, `held_p` is false for good, so the ending row `held_v ==> …` (`:4457-4472`) passes and `forperm` cannot see the folded token: an owning local leaks silently [inferred]. A `fold` leaves `held_p` true, which produces a false leak report.
- **What one `owns_block(p)` becomes in a `requires`** (`heap_owns_block_contract.vpr:59` [read], abbreviated):
  `p != null && WF(p) && offset_of(p) == 0 && acc(loc(block_of(p),-1).tok) && loc(block_of(p),-1).tok && lvloc(block_of(p)) == loc(block_of(p),-2) && acc(lvloc(block_of(p)).lv) && len(block_of(p)) == 1 && len(member(p,0)) == 1 … && acc(loc(member(p,0),0).v_int) && acc(loc(member(p,0),0).d_int) && (d ==> range) && d && forall k … acc(loc(member(p,1),k).v_int) …`

## 8. Structure pointers in `pure` functions
- `pure_function_rules` refuses a parameter whose innermost pointee is a structure (`encode.cpp:8176-8185`) [read].
- `loaded_read` (`:8615-8644`) treats any `Deref` whose base is not a `Formal` as a loaded read. `c->x` is Deref over MemberAddr, so it gets a misleading "loaded from memory" refusal (`:8380`, `:8656`) [read/inferred].
- `pure_clause_ok` (`:8695`) accepts only Reads or ReadsRange atoms with `a->kind == Formal` [read].
- `atom_parameters` (`:8428-8455`) counts only atoms written on a bare `Formal`. An instance argument therefore skips the argument rules at `:8783` and `:8815` [read/inferred].
- `check.cpp:6721` refuses a non-empty path or via; `check.cpp:1438` refuses a range of structures [read].
- `pf_atom_quants` (`lower.cpp:29874-29911`) emits one `acc(root.v_<sfx>, wildcard)` per atom. On a struct pointee `use_cell_type` is an internal error [read].
- `apply_frame` skips sites with a path or via and structure pointees (`:30046`, `:30054`) [read].
- The keep fact's suffix test (`:31043`) fails the same way [read].
- `pf_env` (`:29860`) and `ltype` work for a `Ref` formal [read].

## (a) Size of M4.5e1d
Range `c65f6189^..68384d16`, eight commits [read]:

| Path | Changed lines |
|---|---|
| `src/backend/encode.cpp` | +1074 / −50 |
| `src/vir/check.cpp` | +432 / −2 |
| `src/vir/lower.cpp` | +1718 / −124 |
| `src/vir/vir.h` | +25 / −6 |
| `src/vir/vir.cpp` | +16 / −1 |
| `src/vir/lowered.h` | 39 |
| `src/viper/` (5 files) | +2187 / −6 (`selftest_cases33.inc` alone is 2067) |
| `scripts/lint_viper.py` | +1009 / −15 |
| `tests/` (236 files) | +13947 / −9 (of which `viper-smoke`: 93 files, +10790) |
| **Total** | 291 files, +24640 / −645 |

Parts A-D on the three main files alone: +3224 / −176.

## (b) Surprises for the planner
- 0028 item 13's refusal for predicates was never built. Today a callee with no cell atoms is treated as touching no memory.
- `site_takes_cell` defaults to true for any new kind. Prefer a positive list of kinds, or keep predicate instances out of `contract_atoms`.
- If the encoder adds the implicit `owns(*p)` for an `owning` parameter beside `cell(p)` (`apply_owning`, `encode.cpp:6867`), an unfold inhales a second write permission to `p`'s cells, which makes the state infeasible: silent vacuity [inferred].
- The lint refuses `tok` anywhere outside `requires`/`ensures`/`invariant`/`assert` lines (`scripts/lint_viper.py:101-110`), so predicate bodies will be flagged until the lint learns them (loud).
