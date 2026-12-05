# Every reader of an `OwnsBlock` atom (and of `Expr::b` on an atom): il-analyst-3, H1 step A

Line numbers are as of HEAD 13720dfe, BEFORE step A's edits (so they match `internal/pending/m4.5e2/s5/h1-design-il.md`).
Evidence class: READ (every row: I read the lines named; I ran nothing for this table). `L` = lower.cpp.

## The checker's rule that makes most rows unreachable (check.cpp, new `counted_block_atom_rule`, step A)

A COUNTED atom (an `OwnsBlock` atom with `Expr::b != nullptr`) is accepted by `check_program` ONLY when ALL of:
- K1: it stands in an `ensures` clause (never a `requires`, an invariant, a `check`, a measure, code, under `old`);
- K2: its operand `a` is the `Result` (place `(kResultSiteKey, {}, {})`: no load step, no member path);
- K3: the function is bodiless, trusted (`trusted_reason` set), `allocator == Platform`, `result_init == RefToUninit`,
  not `deallocates`, not `noreturn`, not `pure`, returns a pointer, has exactly ONE parameter, an `Int` (so `Formal 0`),
  exactly ONE `ensures` clause, and `contract_atoms(f)` is empty (no `owns`/`reads`/`live`/range atom beside it);
- K4: the pointee is an integer type (not an enumeration, not `bool`, not `char`-sized: `bits` 16, 32 or 64), never a
  structure, a pointer or an array: the eight types of record 0065 item 1 (`short`, `int`, `long`, `long long`, unsigned);
- K5: `b` is `Formal 0` of an `Int` type, `sub(b)` passes, and it is the only block atom of the function.
Everything else with a `b` on an `OwnsBlock` atom is an error naming record 0065 items 16, 21.

So a counted atom is always THE ONLY site of a bodiless trusted allocation view, in its `ensures`, on its `Result`.
`blocks_of(view).sites` is exactly one element: `in_ensures`, `clause == 0`, `via.empty()`, `block_is_result` true,
`nreq == 0`, `block_formal == -1`, `block_partner == nullptr`, `block_consumes == false`.

Classes: **C** = handles the count (the step that names how is in the last column); **L** = made loud in step A (an
`internal_error` naming record 0065 and the trap); **U** = unreachable for a counted atom, the reason is one of K1 to K5.
"own" = the function being lowered (`cf_`, `fn_.f`); "callee" = a function whose contract a call reads.

## check.cpp

| # | file:function:line | what it does with an atom | class and reason |
|---|---|---|---|
| 1 | check.cpp:Checker::expr, `case Kind::Atom` OwnsBlock branch, 4533-4603 | the contract rules of a block atom: `sub(e.a)`, value form, root, accepted pointer; does NOT walk `e.b` | **C** (step A, this is where the counted rule goes: `sub(e.b)`, K1 to K5, one function `counted_block_atom_rule`) |
| 2 | check.cpp:collect_atoms 1621-1638 | walks `a`, `b`, `c`, `args` of every node, collects `Atom` nodes | **U-safe**: a counted atom's `b` is a `Formal`, not an atom; the walk is generic and needs no change |
| 3 | check.cpp:atoms 1770-1860 (`contract_block_atoms`, 1778) | numbers the atoms, rejects an atom in a forbidden position, duplicates | handles it as any block atom; the position is `ensures` top-level or `||` arm (the AtomCollector shape); no change |
| 4 | check.cpp:block_atoms 2181-2306: duplicate, beside, partner (2189-2230) | per-site duplicate/place checks | **U**: one site only (K5), on `Result` (K2): no partner, no beside |
| 5 | check.cpp:block_atoms `result_init` 2232-2256 | `RefToUninit` needs a pointer result and an `ensures` block atom on the Result | holds for the counted view (K3); no change |
| 6 | check.cpp:block_atoms `deallocates` 2259-2283 | a deallocation view: exactly one pointer parameter, `requires` block atom | **U**: counted view is not `deallocates` (K3) |
| 7 | check.cpp:block_atoms `Allocator::Vlibc` 2286-2307 | a vlibc allocation view has NO parameter | the rule "a view takes no parameter" is for `Vlibc` ONLY (read: `f.params.empty()` at 2302); a Platform view has no parameter rule today. So a counted platform view needs no change here; the counted rule itself refuses `Vlibc` (K3) |
| 8 | check.cpp:range_sites 1694-1768 (block_sites at 1749) | a range atom beside an `owns_block` of the same parameter | **U**: K3 (no range atom in a counted view) |
| 9 | check.cpp:struct_range_neighbours / held_leaf_types 1640-1692 | an `owns_block` atom beside a range over structures | **U**: K3 (`contract_atoms` empty) |
| 10 | check.cpp:init_markers 2368-2460 (block_sites 2434) | parameter markers; `atom_place == PlaceKey{k,{},{}}` for a formal | **U**: counted atom is on the Result (K2), never `{k,{},{}}` for a formal k >= 0 |
| 11 | check.cpp:not_invalidating_markers 2498-2570 | per marked pointer parameter: partners of block sites rooted at k | **U**: the one parameter is an `Int` (K3), not a pointer, so never `not_invalidating` |
| 12 | check.cpp:loop_atom_sites 2575-2680 (`loop_atoms`, `loop_block_atoms`) | invariant atoms | **U**: K1 (a counted atom in an invariant is refused at row 1, before this runs) |
| 13 | check.cpp:pointer_node 255-277 (`Kind::Atom` true) | atoms are pointer-ish nodes | no read of `b`; no change |
| 14 | check.cpp:pure_body_rules 6570-6600 | a `pure` body holds no atom | **U**: K3 (not pure) |
| 15 | check.cpp:Wr expr (sequencing walk) 7307 | `Kind::Atom`: "an atom is contract-only", no operands walked | **U**: contract-only; no change |

## vir.cpp / vir.h

| # | file:function:line | what it does with an atom | class and reason |
|---|---|---|---|
| 16 | vir.cpp:Builder::atom 962-993 (`OwnsBlock` spelling 989) | builds `owns_block(<ptr text>)` | the new `Builder::counted_block_atom` calls it then sets `b`, and spells `owns_block(p, n)` (step A) |
| 17 | vir.cpp:Builder::range_atom 1000-1019 | sets `b` for the range atoms | not an OwnsBlock reader; the model of the counted builder |
| 18 | vir.cpp:AtomCollector::walk 1873-1893 (`Kind::Atom`; `s.base`, `atom_place`) | collects the atom as an `AtomSite` with its guards; does NOT walk `b` | **U-safe**: `b` is a `Formal`; no change |
| 19 | vir.cpp:guard_ok 1825-1851 | an `Atom` is no guard | no change |
| 20 | vir.cpp:reads_heap 1927-1951 | `Atom` reads the heap, returns true before walking `b` | no change |
| 21 | vir.cpp:same_pure_expr 1963-2020 | `Atom` -> `default: false` (never equal) | no change |
| 22 | vir.cpp:atom_place 2082-2146 (2107: `OwnsBlock ? atom.a : ...`) | the place is the pointer's; `b` not read | no change: the count is not part of the place (like a range's) |
| 23 | vir.cpp:atom_partners 2151-2165 | same kind and place; counts compared only for range atoms | step A change: an `OwnsBlock` counted and an uncounted site NEVER partner (record 0065 item 21), and two counted ones partner only on `same_pure_expr` counts. Byte-neutral: no counted atom exists today |
| 24 | vir.cpp:collect_contract_atoms 2249-2262 (2253) | splits block sites from the rest | counted atoms are block sites; no change |
| 25 | vir.cpp:loop_block_atoms 2425 | the `OwnsBlock` atoms of an invariant | **U**: K1 |
| 26 | vir.h:range_offset 1371, is_range_atom 424 | `c`/`b` read for range kinds only | a counted atom is not a range atom; `range_offset` stays null for it |

## lower.cpp: the counted view's OWN contract (reachable: it is lowered by `function(f)` and `wf_method(f)`)

| # | function:line | what it does | class |
|---|---|---|---|
| 27 | `block_atom` 8976-9063 (`blocks_of(*cf_)`, Method/Wf/Call/Ret) | the one place a block atom becomes Viper in a contract: `block_conj` (Method), `block_pure` (Wf), `true` (Call, Ret) | **L** (step A: a counted atom raises "the counted view's contract is not built: record 0065 item 16, step B"; step B: `block_conj`/`block_pure` get the count: `len == n`, quantified cells) |
| 28 | `block_conj` 8862-8935, `block_pure` 8807 | the text; `block_lens` states `len == 1`; `block_cells` gives the one cell at `p` | reached only through row 27 (the guard stops before them for a counted atom); **C** in step B |
| 29 | `block_mode` 8947-8965 | `Uninit` for the result with `result_init` | handles it (the counted view is `Uninit`: no flags) |
| 30 | `framing` 12816-12865 (the `blocks_of(*cf_)` loop over sites; `block_cells(s, ...)`) | a contract READ is framed by the block site's cells | **L** (a counted site there would frame only the cell at `p`; K3 gives no read in the one ensures clause, so unreachable today, and loud anyway) |
| 31 | `set_ctx` 9444-9452, `first_block_site` 8374-8441, `block_sites_before` 8420-8441 | numbering of the block sites before a clause | counts sites only; no change |
| 32 | `site_root`/`block_ptr` 9590-9606, 10385 | lowers `atom->a` (the pointer), index via `blocks_of(*sf).index` | `a` only; `b` is never lowered here; **C** in step B (`block_atom` lowers `*e.b` like `range_atom_value` 10692) |
| 33 | `lower` dispatch 10865-10867 (`OwnsBlock` -> `block_atom`) | | goes through row 27 |
| 34 | `wf_method` 30970-31060 (partner rows by `blocks_of(f)`, tie rows for `site_loads`) | `block_partner(f, site)` null and `site.via` empty for a counted site: both rows skipped | **U**: K2 (no partner, no load) |
| 35 | `wf_method` not_invalidating rows 31120-31140 | `partner == nullptr` -> skipped | **U**: K3 |
| 36 | `has_range_atom` 28855-28895 (`Atom` not `Live`/`OwnsBlock`) | decides one Viper clause per conjunct (`push_clauses`) | a counted atom is NOT a "range atom" there, so the view's `ensures` stays one clause with quantified conjuncts inside; fine for a trusted contract (inhaled, never asserted). Step B decides whether it wants the split |
| 37 | `function` 29046-29200 (`atoms_of(f)`, `fa.nreq`, `fa.nout`) | the method signature and ghost amounts | **U-safe**: counted atoms are not in `FnAtoms`; the view has no ghost amount (K3: no `contract_atoms`) |

## lower.cpp: a CALL of the counted view (reachable: any caller), and scans over callees

| # | function:line | what it does with the callee's block sites | class |
|---|---|---|---|
| 38 | `call` 16592-16606 (`block_result`) | a result that is a fresh block (an `ensures` block site on the Result) needs no split | handles it: same as an uncounted view. UNCLEAR in Silicon: that the distinctness derivation (S36 (k)) still holds when the cells are quantified; the block-level conjuncts (token, liveness) are not quantified, so I expect yes; step B's first positive case decides |
| 39 | `call` 16654-16665 (`block_consumes(callee, bs)`, `ends_lifetime`) | a consuming (`requires`-only) site ends a lifetime | **U**: K1/K3 (the one site is `ensures`, so `block_consumes` is false) |
| 40 | `call` sequencing 16830-16935 (`fb.nreq`, `block_cells(site, ptr)`, `block_arrays`, `block_consumes`) | registers one access per cell of every `requires` block site | **U** for a counted site (K1: `i < fb.nreq`). **L** for the `free` call (`deallocates` callee of an array-allocated pointee; trap T2): S4 |
| 41 | `block_call_rows` 9249-9462 (`fb.nreq`) -> `block_rows` 9378 | the rows of every `requires` block site of a callee | **U** for a counted site (K1). **L** at `block_rows` for the free and any uncounted callee of an array-allocated pointee: S2, S3 |
| 42 | the callee field-set function around 13275-13298 (`blocks_of(callee).sites`, `s.in_ensures -> continue`) | the field set a callee may write | **U**: K1 (skips `ensures` sites) |
| 43 | `writes_in_expr` 21612-21635 | the fields a callee's `requires` block site may write | **U**: K1 |
| 44 | `loop_may_allocate` 26778-26790 | any callee `ensures` block site means the loop may allocate | handles it (existence only): a loop that calls the counted view gets the same leak row (tokens, not cells) as for an uncounted one |
| 45 | `loop_may_fill` 4815-4835 | callee `ensures` sites through a load (`steps_have_load(s.via)`) | **U**: K2 (`via` empty) |
| 46 | `callee_takes_owner` 4708-4745 | callee `requires` sites | **U**: K1 |
| 47 | `loop_calls_reach_cells_of` 5121-5145 (`atoms_of`, `via` non-empty for block sites) | callee atoms that reach a cell | **U**: K2 (`pk.via.empty()`); also reads `atoms_of`, which lacks block sites |
| 48 | `gives_through` 4566-4577 (`pk.root == k`, one load step) | an `ensures` site through `*pp` of formal k | **U**: K2 |
| 49 | `holds_global_at_entry` 4487-4499, `param_leaf_sites_at_entry` 4510-4531 | `requires` sites | **U**: K1 |
| 50 | `block_marker`/`block_mode` for a callee site 8552-8565 | the marker of the result | handles it (`Uninit`) |

## lower.cpp: readers of the function being lowered, body paths (a counted view has NO body)

All **U** by K3 (bodiless): `blocks_of(*fn_.f)`/`blocks_of(f)` of a function that has a statement body never holds a counted site.

| # | function:line | note |
|---|---|---|
| 51 | `returned_owners` 5434-5460 | return rows of a body |
| 52 | `is_heap_program` 8486-8510 (`blocks_of(f).sites.empty()`) | existence only; a counted view makes the unit a heap program, as an uncounted one does |
| 53 | `has_loop_block_site` 8447 | invariants (K1) |
| 54 | `block_partner`/`block_consumes` 8704-8735 | partner: K2/K3 (null); consumes: false |
| 55 | `block_entry_checks` 20487-20520 (`fb.nreq`) | K1 |
| 56 | `leak_exemption` 20405-20470 (`in_ensures` sites of a function with a body) | body return path |
| 57 | `block_returns` 20577-20700 (`block_rows` at 20645, `at_return`) | body return path; **L** at `block_rows` for an uncounted ensures site of an array-allocated pointee (trap 8) |
| 58 | `loop_places`: `blocks_of(*fn_.f)` 21862, 21917, 22027, 22099, 22625, 22727 | loops of a body; these read `requires` sites (`nreq`, `!in_ensures`) or `loop_atoms` (K1) |
| 59 | `owner_loop_sites` 23611 (`loop_block_atoms`), `active_lbs_` 24259 (`lfb.nreq`) | invariants / requires (K1) |
| 60 | `array_block_pointees_` collection 25726 (`contract_block_atoms(f)` over EVERY function, `note(site.atom->a->type)`) | reads the pointer TYPE of every block site of the unit, including a counted one; it keeps only structure pointees (K4: a counted pointee is a scalar), so a counted site adds nothing. No change |
| 61 | synthetic `OwnsBlock` atoms built for owners 26267, 26356 (`b.atom(OwnsBlock, v2, ...)`, `loop_block_atoms(fake)` 26272, 26417) | build UNCOUNTED atoms (`b` null); never counted |
| 62 | `wblock_rows`/`wblock_invariants`/`owner_rows`/`owner_invariants` 27244-28290 (block_cells at 27206, 27254, 27285, 27451, 27604, 27971, 28150, 28291) | rows for carried owners and written invariant sites (uncounted); **L** at S6 for an array-allocated pointee |
| 63 | `flag_follows` 28045-28100 | **L** at S8 |

## lower.cpp: unit-wide scans

| # | function:line | what | class |
|---|---|---|---|
| 64 | `Lowerer::run` 893-913 (`contract_block_atoms(f)` over all functions; `vlibc_block`) | the `vlibc_heap_` scan; the model for the new `array_alloc` pre-pass | **C** (step A adds the pre-pass here) |
| 65 | `has_range_atom`-style walks `28868` | see row 36 | |
| 66 | `lower.cpp` 10131, 10133, 10178, 12289, 12745, 15349, 16748, 19798, 19943, 19958, 20123, 20157, 20206, 21371, 29520, 29700, 29742, 30124, 30179, 30286, 30667, 30687, 31304, 31344, 31357, 31554 (`atom->b`) | every one reads `b` of a RANGE site (`site_is_range`, `is_range_atom`, `range_count`) over `atoms_of(f)`/`fa.sites`, which `contract_atoms` fills without `OwnsBlock` atoms | **U**: a counted atom is never in `FnAtoms`; none is reachable |
| 67 | `range_count`/`range_base` 2805-2825 | `atom.b` of a range atom, refusing an offset | **U**: never called with a block atom |

## The count of the table, by class

Rows 1 to 67 (the three "no change" generic walkers 2, 13, 18 to 21 are listed so a later reader sees they were checked).

- **C** (handles the count; the step that names how): 1 (step A), 16/23 (step A), 27/28/32 (step B: the counted view's text),
  29, 38, 44, 50, 52, 64 (handle it as for an uncounted view or are step A's own pre-pass). Of these the count itself is
  consumed by exactly three places: the checker rule (1), `block_atom`/`block_conj`/`block_pure` (27/28, step B), the
  pre-pass (64).
- **L** (made loud in step A): 27 (counted atom), 30 (framing), S1 (the free view's `requires` in `block_atom`), S2/S3
  (`block_rows`), S4 (call sequencing 40), S5 (three owner value rows), S6 (`owner_rows` and `wblock_rows`), S7
  (`loop_places` heap section), S8 (`flag_follows`).
- **U** (unreachable): 2-15 (K1..K5), 18-26 (generic), 31, 34, 35, 37, 39, 41 (counted site), 42, 43, 45-49, 51-61, 66, 67.

The only readers that SEE a counted atom at all are rows 27/28/30/32/38/44/50: the view's own contract (27-33) and a
call of the view (38, 44, 50). Everything else is a reader of a requires site, a site through a load, a formal's site, a
body or a range atom, and the checker's rule excludes the counted atom from each by K1 to K5.
