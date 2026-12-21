<!-- The planning of M4.7 (2026-12-21). A read-only survey: pointer members, globals, address-taken locals, results, the lint, positions and categories. Tree: cerastes `main` at `6e27aaf7`, the fork at `f60b5cabed`. Nothing was built or run. Kept as the agent wrote it, for the briefings (`.claude/plans/m4-7-function-pointers.md`, section 0). -->

# How object pointers and integers are handled as members, globals, locals and results

I read at commit `6e27aaf7` and ran nothing. Lines marked ~ are approximate, and [inf] marks inference. A bare `:N` continues the file named last.

Root: `/home/mborland/Documents/cerastes/cerastes/`
- `src/backend/encode.cpp`
- `src/vir/{vir.h,vir.cpp,check.cpp,lower.cpp}`
- `src/viper/{emit,prelude,posmap}.cpp`
- `src/driver/report.cpp`
- `scripts/{lint_viper,lint_mutate,viper_mutate,vprdiff,regen_vpr,run_tests}.py`
- `internal/decisions/`

**Main points for sizing**
- Most cell plumbing is generic.
- **Compile-silent traps:**
  - `Type::operator==` makes all new-kind types equal (vir.h:179).
  - `ltype` falls through to `Int` (lower.cpp:198-207).
  - About a dozen sites dereference `*t.int_type`.
  - Parameters and results of a new kind get no automatic fact.
- The lint refuses an `Int` field with a non-standard range in typed views and unknown globals.

## 1. Structure members

**Accepted types.** `struct_info` is at encode.cpp:43349, its kind switch at ~43690.

| Kind | Treatment |
|---|---|
| Integer, bool, enum | `vtype` (default arm) |
| Object pointer | `vtype(f->type, true)`; `void*` and references refused |
| Nested structure | `struct_vtype` |
| Array | `array_vtype` plus a bound check |
| Union | refused (M8) |
| Pointer to function | refused at :43779-43782, "function pointers come with M4.7, decision 0043 item 2" |

- `owning` (:43607) and `ref_to_uninit` (:43657) on a function pointer are refused.
- The sequence look-alike test (~:43559) runs earlier, so function pointers must be classified after it.
- Second net: `struct_type`, check.cpp:1477 (`accepted_pointer`, :1350).

**Cell.** Fields are `v_ptr_<pointee>: Ref` and `d_ptr_<pointee>: Bool`.
- `cell_suffix` is at lower.cpp:3652, the pointer arm at 3667.
- Fields are emitted at prelude.cpp:193-197.
- Member k's cell is `loc(member(r,k),0)` (0043 item 3).

**Ownership.** `owns(*s)` and `owns_block(s)` give, per leaf, `acc` of value and flag, the flag set, and "its range (or `WF`, or `WF_S`...)" (0043 item 9; lower.cpp ~13115-13160, fact at 13150-13153). A pointer member gets WF, never pointee liveness.

**Read and write**
- Read: `mem_read` (16432). Pointers always snapshot (16454), then `result_splits` (16473).
- Write: `store` (~8097), with `ptr_use` at 8128, then `write_fields` (6453).
- Store inside an expression: ~16707-16783.

**Initialization**
- `{a, NULL}` and designated forms: `collect_init_elems`, `init_element_value`, `aggregate_value` (encode.cpp ~27489).
- `{0}` and unmentioned leaves: `zero_leaf` (:35604, pointer arm 35611-35613).
- Copy and assignment (0044): `struct_store` (lower.cpp:7697), `struct_cell_write` (~16480), `struct_ptr_uses` (20317, liveness and WF per pointer leaf).

**Heap**
- `malloc` view: permissions with the flags unknown.
- `calloc` view: `heap_zero_clause` (encode.cpp ~31600; :31616 picks `null_const`).
- 0047 item 2 calls all-bits-zero null "a platform assumption of `calloc`'s view". Function pointers need the same assumption stated [inf].
- Automatic structures: `alloc_struct_method` (lower.cpp:1743), generic per leaf.

## 2. Globals and `static` locals

**Accepted pointer initializers** (`read_global_init`, encode.cpp:17233, pointer arm 17260):
- None or a null constant gives `Null`.
- `&g`, or an array's decay, gives `Addr`.
- `address_target` (:17028) refuses `&g.m`, string literals, compound literals, nonzero offsets and pointee conversions.
- It also refuses `abk_routine`: "the address of a function (M4.7)" (:17034).

**Where the value becomes known.** `program_start`'s `ensures` (`program_start_method`, lower.cpp:1906):
- Structure leaves: 2033-2051.
- Scalars: 2086-2104.
- Arrays: lambda ~2290-2305, plus ~2410 and ~2504.

**Known or unknown** (0041 item 3)
- Known: internal linkage, `static` locals, C externals with an initializer.
- Unknown (range or WF only): C tentative definitions and C++ externals.
- Code: encode.cpp ~17333, `make_unknown` ~17373.
- `resolve_global_inits` (18842) propagates unknown to `Addr` targets.

**Atoms**
- `owns(g)` or `reads(g)` is explicit in contracts.
- `main` receives everything from `program_start`.
- `static` locals have an implicit `owns` (0041 items 7 and 12).
- Otherwise the message is "needs `owns(g)` in its contract" (lower.cpp ~8155).

**What `= f` needs** [inf]
- A new `GlobalInit` kind (vir.h:962) and a function target in `Global` (:1001) and `GlobalLeaf` (:985). Today's target is `const Global*`.
- A branch before `address_target` at four readers: scalar (:17260), structure leaf (:18087), `read_array_element` (:18364) and `address_constant` (~:17143).
- A case in `global_value` (check.cpp:2138).
- Arms in the lowering switches above.
- An invariant for the unknown case, and a method body to hold the conversion's proof obligation. 0041 item 5 re-checks initializer obligations in every prologue.
- No `addr_init_` entry, since a function has no writable cell.

## 3. Address-taken locals

- `alloc_cell` (lower.cpp:5951) and `alloc_methods` (1142) are generic through `cell_suffix`.
- `scope_end` (~5995) is generic, except for owner rows on owning variables.
- `dummy_value` (3560) gives `null` for a pointer and an internal error for an unknown kind, so it is safe.

Pointer-specific:
- The initializer or assignment is a `ptr_use` (21847, 21867, 21883).
- Loops add WF through `cell_range_inv` (32646).
- Case splits follow loads.

A pointer local that is not address-taken also gets automatic loop invariants (26387, 28517, 29543). An integer one gets a range invariant (~28462).

## 4. Function results

**Reader.** `routine_vtype` (encode.cpp ~6119) calls `signature_vtype` (:647), then `vtype`. The checker accepts through `accepted_pointer` (check.cpp:3734).

**Automatic facts** (`function()`, lower.cpp:33416)
- Integer result: range `ensures`. Pointer result: `ensures WF(res)`. Both at ~33588-33604.
- Parameters: range at ~33540, WF at ~33552-33564.
- These are independent `if`s, so a new kind silently gets nothing. `__wf` methods mirror this (36683-36759).

**`return e;`** (~22395-22470)
1. `full_expr(..., is_ptr)` (22413), a liveness use.
2. Assign `res`, then scope exits.
3. For a pointer to a structure, a `permission` WF row (22432-22440).
4. `postconditions` (~24528): an `internal` WF assert, then one assert per user `ensures`.

**Caller** (~19945-19985)
- It learns WF plus the user's `ensures`, but not liveness.
- `result_splits` (22663) adds case splits, unless the result is a fresh block (19957).

**Contract forms**
- 0037 item 3: "A contract may relate the result to the parameters and to NULL".
- `*result` is allowed; `old(*result)` is rejected (0040 item 4).
- 0052 item 2: an `ensures` atom with no `requires` partner gets an output amount, `none < o && o <= write`.
- 0052 item 2a: bodiless contracts allow only `== NULL` and `!= NULL` forms.
- Partnerless atoms do not apply to a function pointer, which has no cell [inf].

## 5. Site classification

`is_ptr()` appears on these many lines: encode.cpp 145, check.cpp 126, lower.cpp 113, vir.cpp 25, vir.h 1.

**(a) Generic**
- `use_cell_type`, `cell_value`, `cell_flag`, `value_perm`, `flag_perm`, `write_fields`
- `alloc_cell`, `alloc_methods`, `alloc_struct_method`, the array alloc/zero methods
- `struct_store` leaf moves, `scope_end` base rows, `mem_read`'s non-pointer path
- `program_start` permission and flag rows

**(b) Falls through to `*int_type`.** lower.cpp has about 35 dereference lines in total. These are the pointer/bool/else ones:
- Read in context: `cell_suffix` 3681, `element_range` 6204, `cell_range` 11496, atom facts 13153, `fkey` 15593-15623, `cell_range_inv` 32654.
- Seen by grep only: 9225, 9295, 9691, 28443, 34131, 35368, 36522, 36720, 36759.

`ToBool` (17056) falls through to `!= 0`, and `==` (17738) to plain equality. Both are right for an `Int` representation [inf].

**(c) Must not apply to a function pointer**
- Validity: `wf_expr` 11467, `ptr_use` 7497, `struct_ptr_uses` 20317, `one_past_end` ~7546, `global_live_disjunct` 13999.
- Splits: `result_splits` 22663, `split_candidates` ~22490.
- Ownership: 4265-4651, 5538-5911, 8174-8189, 16768-16783.
- Loops: 26387, 28517, 29543, 30779-30876, 32045, 32372.
- Uses in calls, conditionals and copies: 19713, 20577, 20626.

`has_effect` (20452) turns a pointer `?:` into an `if` so cell receivers resolve. A function pointer does not need it [inf].

**Zero-value sites: 16**
- lower.cpp (11): 1351, 1365, 1463, 1580, 1734, 2345, 2361, 2418, 2520, 6511, and `dummy_value` 3560.
- encode.cpp (5): 17986, 18547, 31616, 35611, 36106.

With `Int` and 0 as null, the ten lower.cpp ternaries are already right [inf]. `dummy_value` needs its own arm. The encode.cpp sites need the null node kind decided.

## 6. Lint

**Fields.** I found no allow-list of suffixes. Two rules matter:
- `zero_literal` (lint_viper.py:1712) maps an `Int` field to `0`, so known `v_fn_<k>` values pass `program_start` [inf].
- `_leaf_kind` (4820) classes any other suffix as `int`. Its range must then be in `VIEW_INT_RANGES` or `VIEW_STANDARD_RANGES`.
- That check is in `view_problem` (4830, scalar leaf ~5012-5024), `_std_type_range` (11660) and `_own_int_range` (~1750).

A new family therefore needs a `_leaf_kind` and a pinned range there, unless it reuses a standard range [inf].

**Domain and functions**
- `lint_domain` (889) fixes the four axioms, and the `Block` functions are "a closed list" (~355).
- Bodyless top-level functions are refused.
- A function with a body that is neither prelude nor `pf_` "applies only prelude functions" (`lint_inert_functions`, 16168).

**Methods.** I found no rule refusing an unknown method name with a body. It must satisfy:
- Global facts as its first `requires` (`lint_globals` 2641, ~2923-2933).
- A `decreases` clause (`lint_termination_clauses` 21856).
- Amount bounds (`lint_ghost_amounts` 3019).
- Literal and read-only groups equal to what its body and callees hold (`lint_literals` 19754, `lint_read_only` 20148). A dispatcher must hold the union of its targets' groups [inf].
- Heap leak rows (7188, 7250).
- A map entry per check line, and no `inhale`, `assume` or `wildcard`.

**Prefix-sensitive places**
- The type witness is allowed only on `f_...`, `pg_...__wf` and `program_start` (17475).
- `witness_groups` reads only `f_`, `pf_`, `pg_` (17562).
- `lint_mutate.py:346` `KINDS` and `viper_mutate.py:353` `CALL_LINE_RE` also name prefixes.
- So `fnptr_call_<k>` with structure pointer formals cannot carry a witness today.

**Tests** (`scripts/test_lint_viper.py`)
- Fields and memory: MemoryModelTests 2132, HeapViewTests 4500, ArrayAllocationTests 6348.
- Globals: GlobalsTests 3159, StructGlobalTests 3532, ArrayGlobalRowTests 9946.
- Methods: BodylessTests 244, MapCoverageTests 329, TerminationClauseTests 945, GhostAmountTests 2692, InertFunctionTests 9199, LeakRowPresenceTests 23455, LiteralBlockTests 33212, ReadOnlyBlockTests 34137.

## 7. Token check, regeneration, positions

- **Token check:** `scripts/viper_tokens/token_check.py` compares Silicon's parser leaves with the lint's code view. I read only its test's header, which mentions no method names. I did not open `allowed.txt`.
- **`regen_vpr.py` and `vprdiff.py`:** neither lists method names. `vprdiff` is a byte comparison with `--allow`, and new files are ignored without `--strict-new`.
- **Position map:** one entry per check on a Viper line, giving id, category, file, line, column, message and optional note. A method head has no entry, so nothing ties a method to a C function.

**Synthesized methods today**

| Method | Position | Category |
|---|---|---|
| `alloc_<t>` | earliest declaration using it (`alloc_site`, lower.cpp:3768) | `internal` |
| `program_start` | each global's location | `internal` |
| `__wf` (`wf_method`, 35899) `requires` | the function | `internal` |
| `__wf` body checks | the clause | user categories, e.g. `permission` |

**`map_errors`** (report.cpp:118)
- It matches on Viper line and error id.
- No entry is a failure, "which the position map does not explain" (:154).
- `internal` prints as a cerastes bug.
- Several different entries for one line and id are also a failure.

**Choosing a line and category in a dispatcher**
- Follow `__wf`: `emit_assert(body, cond, meta("<category>", loc, message))` before each target call. `meta` is at lower.cpp:3588 and supports a note.
- Add a `call.precondition` backstop marked `internal` (pattern at 19881).
- One `ensures` line maps to one C position. For per-target errors, assert the postcondition inside each branch [inf].
- Categories are limited by `MAP_CATEGORIES` (lint_viper.py:415). A new one also needs 0011 item 10's five table copies.

**Order.** Methods are built at lower.cpp ~980-1003: functions, `__wf`, `check_cycles`, allocations, `program_start`. A call through a pointer is not a named callee, so recursion through a dispatcher needs its own termination rule [inf].

## Current refusals and gaps

- **Indirect call:** encode.cpp:25446-25449, "a call that does not name a function (through a pointer, or a member)".
- **Existing pins that change:** these three, plus the marker, range and arithmetic pins under `tests/memory/negative/`.
  - `tests/scalar/negative/reject_function_pointer.c`
  - `tests/memory/negative/reject_struct_function_pointer_member.c`
  - `tests/annotations/negative/requires_on_function_pointer.cpp`
- **Not verified:** lint behaviour was read, not run. I did not read the address-taking guards in `annotation_checks.cpp` (~169, 667, 2831, 2901) in detail.
